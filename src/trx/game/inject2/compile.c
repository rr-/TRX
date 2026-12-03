#include <trx/game/inject2/compile.h>

#include <trx/av/image.h>
#include <trx/core/filesystem.h>
#include <trx/core/hash.h>
#include <trx/core/json.h>
#include <trx/core/memory.h>
#include <trx/core/strings.h>
#include <trx/game/catalog/manager.h>
#include <trx/game/inject2/layout.h>
#include <trx/game/inject2/manifest.h>
#include <trx/game/inject2/wad2.h>
#include <trx/game/inject2/zip.h>

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define M_MAX_SYMBOLS 1024
#define M_TEST_STRUCTURE_HASH 5
#define M_MAX_HASHED_RECORDS 512

typedef struct {
    uint8_t *data;
    size_t size;
    size_t capacity;
} M_BUF;

typedef struct {
    int32_t context;
    int32_t slot;
    const char *name;
} M_SYMBOL;

typedef struct {
    const char *dir;
    ZIP *zip;
    M_SYMBOL symbols[M_MAX_SYMBOLS];
    int32_t symbol_count;
    const INJECT2_WAD2_SLOT *slots;
    int32_t slot_count;
    char *error;
} M_CTX;

typedef struct {
    char *name;
    M_BUF records;
    bool first;
} M_BLOCK_TEXT;

typedef struct {
    M_BLOCK_TEXT *block;
    int64_t model_id;
    int64_t anim_id;
    int32_t word_count;
} M_FRAME_RUN;

typedef struct {
    char *text;
    int32_t count;
    int32_t last_id;
    int64_t last_params[5];
} M_SAMPLES;

typedef struct {
    INJECT2_PAYLOAD *items;
    int32_t count;
} M_PAYLOADS;

static void M_Put(M_BUF *const buf, const void *const data, const size_t size)
{
    if (buf->size + size > buf->capacity) {
        size_t capacity = buf->capacity == 0 ? 4096 : buf->capacity;
        while (capacity < buf->size + size) {
            capacity *= 2;
        }
        buf->data = Memory_Realloc(buf->data, capacity);
        buf->capacity = capacity;
    }
    memcpy(buf->data + buf->size, data, size);
    buf->size += size;
}

static void M_PutU32(M_BUF *const buf, const uint32_t value)
{
    M_Put(buf, &value, sizeof(value));
}

static void M_PutBuf(M_BUF *const buf, const M_BUF *const src)
{
    M_Put(buf, src->data, src->size);
}

static void M_Free(M_BUF *const buf)
{
    Memory_FreePointer(&buf->data);
    buf->size = 0;
    buf->capacity = 0;
}

static bool M_Fail(M_CTX *const ctx, const char *const fmt, ...)
{
    if (ctx->error == nullptr) {
        va_list va;
        va_start(va, fmt);
        char text[512];
        vsnprintf(text, sizeof(text), fmt, va);
        va_end(va);
        ctx->error = Memory_DupStr(text);
    }
    return false;
}

// Reads a file of the mod, from its zip or from its folder.
static bool M_LoadFile(
    const M_CTX *const ctx, const char *const rel, char **const out_data,
    size_t *const out_size)
{
    *out_data = nullptr;
    *out_size = 0;
    if (rel == nullptr || strstr(rel, "..") != nullptr) {
        return false;
    }
    if (ctx->zip != nullptr) {
        return IS_OK(Zip_Read(ctx->zip, rel, out_data, out_size));
    }
    char *const path = String_Format("%s/%s", ctx->dir, rel);
    const bool ok = IS_OK(FS_Load(path, out_data, out_size));
    Memory_Free(path);
    return ok;
}

static IMAGE *M_LoadImage(const M_CTX *const ctx, const char *const rel)
{
    char *data = nullptr;
    size_t size = 0;
    IMAGE *image = nullptr;
    if (M_LoadFile(ctx, rel, &data, &size)
        && !IS_OK(
            Image_CreateFromMemory((const uint8_t *)data, size, &image))) {
        image = nullptr;
    }
    Memory_FreePointer(&data);
    return image;
}

static size_t M_ScalarSize(const INJECT2_TYPE type)
{
    switch (type) {
    case INJECT2_U8:
    case INJECT2_S8:
        return 1;
    case INJECT2_S16:
    case INJECT2_U16:
        return 2;
    case INJECT2_S32:
    case INJECT2_U32:
    case INJECT2_F32:
        return 4;
    case INJECT2_F64:
        return 8;
    default:
        return 0;
    }
}

static bool M_PutScalar(
    M_CTX *const ctx, M_BUF *const buf, const INJECT2_TYPE type,
    const int64_t value)
{
    switch (type) {
    case INJECT2_U8:
    case INJECT2_S8: {
        const uint8_t v = (uint8_t)value;
        M_Put(buf, &v, 1);
        return true;
    }
    case INJECT2_S16:
    case INJECT2_U16: {
        const uint16_t v = (uint16_t)value;
        M_Put(buf, &v, 2);
        return true;
    }
    case INJECT2_S32:
    case INJECT2_U32: {
        const uint32_t v = (uint32_t)value;
        M_Put(buf, &v, 4);
        return true;
    }
    default:
        return M_Fail(ctx, "type %d is not an integer", type);
    }
}

static bool M_IsNumber(const JSON_VALUE *const value)
{
    return value != nullptr && value->type == JSON_TYPE_NUMBER;
}

static bool M_EncodeRecord(
    M_CTX *ctx, M_BUF *buf, const M_RECORD *record, const JSON_VALUE *value);

static bool M_EncodeValue(
    M_CTX *const ctx, M_BUF *const buf, const M_FIELD *const field,
    const JSON_VALUE *const value)
{
    switch (field->type) {
    case INJECT2_U8:
    case INJECT2_S8:
    case INJECT2_S16:
    case INJECT2_U16:
    case INJECT2_S32:
    case INJECT2_U32:
        if (!M_IsNumber(value)) {
            return M_Fail(ctx, "%s: expected a number", field->name);
        }
        return M_PutScalar(ctx, buf, field->type, JSON_ValueGetInt64(value, 0));

    case INJECT2_F32: {
        const float v = (float)JSON_ValueGetDouble(value, 0.0);
        M_Put(buf, &v, 4);
        return true;
    }

    case INJECT2_F64: {
        const double v = JSON_ValueGetDouble(value, 0.0);
        M_Put(buf, &v, 8);
        return true;
    }

    case INJECT2_STRING: {
        const char *const text = JSON_ValueGetString(value, nullptr);
        if (text == nullptr) {
            return M_Fail(ctx, "%s: expected a string", field->name);
        }
        const uint32_t length = (uint32_t)strlen(text);
        M_PutU32(buf, length);
        M_Put(buf, text, length);
        return true;
    }

    case INJECT2_OBJREF: {
        if (M_IsNumber(value)) {
            M_PutU32(buf, 0);
            M_PutU32(buf, (uint32_t)JSON_ValueGetInt64(value, 0));
            return true;
        }
        const JSON_OBJECT *const obj = JSON_ValueAsObject(value);
        if (obj == nullptr) {
            return M_Fail(ctx, "%s: expected an object reference", field->name);
        }
        const JSON_VALUE *v;
        if ((v = JSON_ObjectGetValue(obj, "static2d")) != nullptr) {
            M_PutU32(buf, 1);
            M_PutU32(buf, (uint32_t)JSON_ValueGetInt64(v, 0));
            return true;
        }
        if ((v = JSON_ObjectGetValue(obj, "static3d")) != nullptr) {
            M_PutU32(buf, 2);
            M_PutU32(buf, (uint32_t)JSON_ValueGetInt64(v, 0));
            return true;
        }
        const char *const name = JSON_ObjectGetString(obj, "symbol", nullptr);
        if (name == nullptr) {
            return M_Fail(ctx, "%s: unknown object reference", field->name);
        }
        for (int32_t i = 0; i < ctx->symbol_count; i++) {
            if (ctx->symbols[i].context == 0
                && strcmp(ctx->symbols[i].name, name) == 0) {
                M_PutU32(buf, 3);
                M_PutU32(buf, (uint32_t)ctx->symbols[i].slot);
                return true;
            }
        }
        return M_Fail(ctx, "%s: no object symbol named %s", field->name, name);
    }

    case INJECT2_SYMREF: {
        const JSON_OBJECT *const obj = JSON_ValueAsObject(value);
        const char *const name = obj != nullptr
            ? JSON_ObjectGetString(obj, "symbol", nullptr)
            : nullptr;
        if (name == nullptr) {
            return M_Fail(ctx, "%s: expected a symbol", field->name);
        }
        for (int32_t i = 0; i < ctx->symbol_count; i++) {
            if (strcmp(ctx->symbols[i].name, name) == 0) {
                const int16_t index = (int16_t)i;
                M_Put(buf, &index, 2);
                return true;
            }
        }
        return M_Fail(ctx, "%s: no symbol named %s", field->name, name);
    }

    case INJECT2_RECORD:
        return M_EncodeRecord(ctx, buf, field->record, value);
    }
    return M_Fail(ctx, "%s: unhandled type", field->name);
}

static bool M_EncodeSidecar(
    M_CTX *const ctx, M_BUF *const buf, const M_FIELD *const field,
    const JSON_VALUE *const value)
{
    const char *const rel = JSON_ValueGetString(value, nullptr);
    if (rel == nullptr) {
        return M_Fail(ctx, "%s: expected a file name", field->name);
    }

    if (field->sidecar == INJECT2_SIDECAR_RAW) {
        char *data = nullptr;
        size_t size = 0;
        if (!M_LoadFile(ctx, rel, &data, &size)) {
            return M_Fail(ctx, "%s: cannot read %s", field->name, rel);
        }
        bool ok = true;
        if (field->array == INJECT2_ARRAY_PREFIX) {
            ok = M_PutScalar(ctx, buf, field->count_type, (int64_t)size);
        }
        M_Put(buf, data, size);
        Memory_Free(data);
        return ok;
    }

    IMAGE *const image = M_LoadImage(ctx, rel);
    if (image == nullptr) {
        return M_Fail(ctx, "%s: cannot decode %s", field->name, rel);
    }
    M_Put(
        buf, image->data,
        (size_t)image->width * image->height * sizeof(RGBA_8888));
    Image_Free(image);
    return true;
}

// Reads the values of an array from a file of the mod that holds them as plain
// little-endian numbers of the type of the field.
static bool M_EncodeArrayFile(
    M_CTX *const ctx, M_BUF *const buf, const M_FIELD *const field,
    const JSON_VALUE *const value)
{
    const char *const rel = JSON_ValueGetString(value, nullptr);
    const size_t width = M_ScalarSize(field->type);
    char *data = nullptr;
    size_t size = 0;
    if (width == 0 || width > 4 || !M_LoadFile(ctx, rel, &data, &size)) {
        return M_Fail(ctx, "%s: cannot read %s", field->name, rel);
    }
    const size_t count = size / width;
    bool ok = size % width == 0;
    if (!ok) {
        M_Fail(ctx, "%s: %s is not a whole number of values", field->name, rel);
    } else if (field->array == INJECT2_ARRAY_PREFIX) {
        ok = M_PutScalar(ctx, buf, field->count_type, (int64_t)count);
    } else if (
        field->array == INJECT2_ARRAY_FIXED
        && (int32_t)count != field->fixed_count) {
        ok = M_Fail(
            ctx, "%s: expected %d values, got %d", field->name,
            field->fixed_count, (int32_t)count);
    }
    for (size_t i = 0; ok && i < count; i++) {
        int64_t v = 0;
        const uint8_t *const p = (const uint8_t *)data + i * width;
        for (size_t b = 0; b < width; b++) {
            v |= (int64_t)p[b] << (8 * b);
        }
        if (field->type == INJECT2_S16) {
            v = (int16_t)v;
        } else if (field->type == INJECT2_S8) {
            v = (int8_t)v;
        } else if (field->type == INJECT2_S32) {
            v = (int32_t)v;
        }
        ok = M_PutScalar(ctx, buf, field->type, v);
    }
    Memory_Free(data);
    return ok;
}

static bool M_EncodeField(
    M_CTX *const ctx, M_BUF *const buf, const M_FIELD *const field,
    const JSON_VALUE *const value)
{
    if (value == nullptr) {
        return M_Fail(ctx, "missing field %s", field->name);
    }
    if (field->sidecar != INJECT2_SIDECAR_NONE) {
        return M_EncodeSidecar(ctx, buf, field, value);
    }
    if (field->array == INJECT2_ARRAY_NONE) {
        return M_EncodeValue(ctx, buf, field, value);
    }

    if (JSON_ValueGetString(value, nullptr) != nullptr
        && field->type != INJECT2_STRING && field->type != INJECT2_RECORD) {
        return M_EncodeArrayFile(ctx, buf, field, value);
    }

    const JSON_ARRAY *const arr = JSON_ValueAsArray(value);
    if (arr == nullptr) {
        return M_Fail(ctx, "%s: expected an array", field->name);
    }
    if (field->array == INJECT2_ARRAY_PREFIX) {
        if (!M_PutScalar(ctx, buf, field->count_type, (int64_t)arr->length)) {
            return false;
        }
    } else if (
        field->array == INJECT2_ARRAY_FIXED
        && (int32_t)arr->length != field->fixed_count) {
        return M_Fail(
            ctx, "%s: expected %d values, got %d", field->name,
            field->fixed_count, (int32_t)arr->length);
    }
    for (const JSON_ARRAY_ELEMENT *e = arr->start; e != nullptr; e = e->next) {
        if (!M_EncodeValue(ctx, buf, field, e->value)) {
            return false;
        }
    }
    return true;
}

static bool M_EncodeFields(
    M_CTX *const ctx, M_BUF *const buf, const M_RECORD *const record,
    const JSON_OBJECT *const obj)
{
    for (int32_t i = 0; i < record->field_count; i++) {
        const M_FIELD *const field = &record->fields[i];
        if (!M_EncodeField(
                ctx, buf, field, JSON_ObjectGetValue(obj, field->name))) {
            return false;
        }
    }
    return true;
}

static bool M_EncodeRecord(
    M_CTX *const ctx, M_BUF *const buf, const M_RECORD *const record,
    const JSON_VALUE *const value)
{
    if (record->is_struct) {
        const JSON_ARRAY *const arr = JSON_ValueAsArray(value);
        if (arr == nullptr || (int32_t)arr->length != record->field_count) {
            return M_Fail(
                ctx, "%s: expected %d values", record->name,
                record->field_count);
        }
        const JSON_ARRAY_ELEMENT *e = arr->start;
        for (int32_t i = 0; i < record->field_count; i++, e = e->next) {
            if (!M_EncodeValue(ctx, buf, &record->fields[i], e->value)) {
                return false;
            }
        }
        return true;
    }

    const JSON_OBJECT *const obj = JSON_ValueAsObject(value);
    if (obj == nullptr) {
        return M_Fail(ctx, "%s: expected an object", record->name);
    }

    if (record->cases == nullptr) {
        return M_EncodeFields(ctx, buf, record, obj);
    }

    const char *const kind = JSON_ObjectGetString(obj, "kind", nullptr);
    for (int32_t i = 0; kind != nullptr && i < record->case_count; i++) {
        const M_CASE *const c = &record->cases[i];
        if (strcmp(c->name, kind) != 0) {
            continue;
        }
        return M_PutScalar(
                   ctx, buf, record->discriminator_type, c->discriminator)
            && M_EncodeFields(ctx, buf, record, obj)
            && M_EncodeFields(ctx, buf, c->record, obj);
    }
    return M_Fail(
        ctx, "%s: unknown kind %s", record->name, kind ? kind : "(none)");
}

static bool M_EncodeTexturePages(
    M_CTX *const ctx, M_BUF *const buf, const JSON_ARRAY *const pages)
{
    for (int32_t pass = 0; pass < 2; pass++) {
        for (const JSON_ARRAY_ELEMENT *e = pages->start; e != nullptr;
             e = e->next) {
            const JSON_OBJECT *const page = JSON_ValueAsObject(e->value);
            const char *const rel = page == nullptr
                ? nullptr
                : JSON_ObjectGetString(
                      page, pass == 0 ? "rgba" : "indexed", nullptr);
            IMAGE *const image =
                rel != nullptr ? M_LoadImage(ctx, rel) : nullptr;
            if (image == nullptr) {
                return M_Fail(ctx, "texture page %s cannot be read", rel);
            }
            const int32_t count = image->width * image->height;
            if (pass == 0) {
                M_Put(buf, image->data, count * sizeof(RGBA_8888));
            } else {
                for (int32_t i = 0; i < count; i++) {
                    M_Put(buf, &image->data[i].r, 1);
                }
            }
            Image_Free(image);
        }
    }
    return true;
}

static const INJECT2_BLOCK *M_FindBlock(const char *const name)
{
    for (const INJECT2_BLOCK *b = g_Inject2Blocks; b->chunk_type >= 0; b++) {
        if (strcmp(b->name, name) == 0) {
            return b;
        }
    }
    return nullptr;
}

// Writes one block: its type, element count and length, then its records.
static bool M_EncodeBlock(
    M_CTX *const ctx, M_BUF *const out, const INJECT2_BLOCK *const block,
    const JSON_VALUE *const value)
{
    const JSON_ARRAY *const arr = JSON_ValueAsArray(value);
    if (arr == nullptr) {
        return M_Fail(ctx, "%s: expected an array", block->name);
    }

    M_BUF body = {};
    bool ok = true;
    if (block->special == INJECT2_SPECIAL_TEXTURE_PAGES) {
        ok = M_EncodeTexturePages(ctx, &body, arr);
    } else if (block->special == INJECT2_SPECIAL_U32_LIST) {
        for (const JSON_ARRAY_ELEMENT *e = arr->start; ok && e != nullptr;
             e = e->next) {
            ok = M_PutScalar(
                ctx, &body, INJECT2_U32, JSON_ValueGetInt64(e->value, 0));
        }
    } else {
        for (const JSON_ARRAY_ELEMENT *e = arr->start; ok && e != nullptr;
             e = e->next) {
            ok = M_EncodeRecord(ctx, &body, block->record, e->value);
            if (ok && block->chunk_type == 8) {
                const JSON_OBJECT *const sym = JSON_ValueAsObject(e->value);
                if (ctx->symbol_count >= M_MAX_SYMBOLS) {
                    ok = M_Fail(ctx, "too many symbols");
                } else {
                    ctx->symbols[ctx->symbol_count++] = (M_SYMBOL) {
                        .context = JSON_ObjectGetInt(sym, "context", -1),
                        .slot = JSON_ObjectGetInt(sym, "slot", -1),
                        .name = JSON_ObjectGetString(sym, "name", ""),
                    };
                }
            }
        }
    }

    if (ok) {
        M_PutU32(out, (uint32_t)block->block_type);
        M_PutU32(out, (uint32_t)arr->length);
        M_PutU32(out, (uint32_t)body.size);
        M_PutBuf(out, &body);
    }
    M_Free(&body);
    return ok;
}

// Writes the blocks grouped into chunks, the chunks in the order the format
// fixes, and the blocks of each chunk in the order the mod lists them.
static bool M_EncodeChunks(
    M_CTX *const ctx, M_BUF *const out, const JSON_ARRAY *const blocks)
{
    M_BUF chunks = {};
    uint32_t chunk_count = 0;
    bool ok = true;

    INJECT2_WAD2_BLOCK *wad_blocks = nullptr;
    int32_t wad_count = 0;
    for (const JSON_ARRAY_ELEMENT *e = blocks ? blocks->start : nullptr;
         ok && e != nullptr; e = e->next) {
        const JSON_OBJECT *const obj = JSON_ValueAsObject(e->value);
        if (obj == nullptr || obj->start == nullptr
            || strcmp(obj->start->name->string, "wad2") != 0) {
            continue;
        }
        char *file = nullptr;
        size_t file_size = 0;
        char *error = nullptr;
        const char *const rel = JSON_ValueGetString(obj->start->value, nullptr);
        if (wad_blocks != nullptr) {
            ok = M_Fail(ctx, "a mod can have only one wad2 entry");
        } else if (!M_LoadFile(ctx, rel, &file, &file_size)) {
            ok = M_Fail(ctx, "cannot read %s", rel ? rel : "(none)");
        } else if (!IS_OK(Wad2_Expand(
                       (const uint8_t *)file, file_size, ctx->slots,
                       ctx->slot_count, &wad_blocks, &wad_count, &error))) {
            ok = M_Fail(ctx, "%s: %s", rel, error ? error : "?");
        }
        Memory_FreePointer(&error);
        Memory_FreePointer(&file);
    }

    for (const INJECT2_CHUNK *chunk = g_Inject2Chunks;
         ok && chunk->chunk_type >= 0; chunk++) {
        M_BUF body = {};
        uint32_t block_count = 0;
        for (const JSON_ARRAY_ELEMENT *e = blocks ? blocks->start : nullptr;
             ok && e != nullptr; e = e->next) {
            const JSON_OBJECT *const obj = JSON_ValueAsObject(e->value);
            if (obj == nullptr || obj->start == nullptr) {
                ok = M_Fail(ctx, "a block is not an object");
                break;
            }
            const char *const name = obj->start->name->string;
            if (strcmp(name, "wad2") == 0) {
                for (int32_t i = 0; i < wad_count; i++) {
                    if (wad_blocks[i].chunk_type != chunk->chunk_type) {
                        continue;
                    }
                    M_PutU32(&body, (uint32_t)wad_blocks[i].block_type);
                    M_PutU32(&body, wad_blocks[i].count);
                    M_PutU32(&body, (uint32_t)wad_blocks[i].size);
                    M_Put(&body, wad_blocks[i].data, wad_blocks[i].size);
                    block_count++;
                }
                continue;
            }
            const INJECT2_BLOCK *const block = M_FindBlock(name);
            if (block == nullptr) {
                ok = M_Fail(ctx, "unknown block %s", name);
                break;
            }
            if (block->chunk_type != chunk->chunk_type) {
                continue;
            }
            ok = M_EncodeBlock(ctx, &body, block, obj->start->value);
            block_count++;
        }
        if (ok && block_count > 0) {
            M_PutU32(&chunks, (uint32_t)chunk->chunk_type);
            M_PutU32(&chunks, (uint32_t)chunk->version);
            M_PutU32(&chunks, block_count);
            M_PutU32(&chunks, (uint32_t)body.size);
            M_PutBuf(&chunks, &body);
            chunk_count++;
        }
        M_Free(&body);
    }
    if (ok) {
        M_PutU32(out, chunk_count);
        M_PutBuf(out, &chunks);
    }
    M_Free(&chunks);
    Wad2_FreeBlocks(wad_blocks, wad_count);
    return ok;
}

// Returns the slot a call argument gives: an integer, or a name that the
// catalog of the context holds.
static bool M_ResolveSlot(
    M_CTX *const ctx, const MOD_ARG *const arg, const CATALOG_CONTEXT context,
    int32_t *const out)
{
    if (arg->text == nullptr) {
        *out = (int32_t)arg->number;
        return true;
    }
    const CATALOG_ID id = Catalog_KeyToID(context, arg->text, NO_CATALOG_ID);
    const int32_t slot =
        id == NO_CATALOG_ID ? -1 : Catalog_IDToSlot(context, id, -1);
    if (slot < 0) {
        return M_Fail(ctx, "the catalog has no slot named %s", arg->text);
    }
    *out = slot;
    return true;
}

static void M_PutText(M_BUF *const buf, const char *const text)
{
    M_Put(buf, text, strlen(text));
}

static void M_PutNumber(M_BUF *const buf, const int64_t number)
{
    char text[32];
    snprintf(text, sizeof(text), "%lld", (long long)number);
    M_PutText(buf, text);
}

static bool M_RenderValue(
    M_CTX *ctx, M_BUF *buf, const MOD_VALUE *value, const char *kind);

// Writes the arguments of a call as the fields of an object, and the name of
// the call as its kind when kind is not nullptr.
static bool M_RenderFields(
    M_CTX *const ctx, M_BUF *const buf, const MOD_VALUE *const call,
    const char *const kind)
{
    bool has_kind = false;
    for (int32_t i = 0; i < call->count; i++) {
        has_kind |=
            call->keys[i] != nullptr && strcmp(call->keys[i], "kind") == 0;
    }
    M_PutText(buf, "{");
    bool first = true;
    if (kind != nullptr && !has_kind) {
        M_PutText(buf, "kind:\"");
        M_PutText(buf, kind);
        M_PutText(buf, "\"");
        first = false;
    }
    for (int32_t i = 0; i < call->count; i++) {
        if (call->keys[i] == nullptr) {
            return M_Fail(ctx, "%s: an argument has no name", call->text);
        }
        if (!first) {
            M_PutText(buf, ",");
        }
        first = false;
        M_PutText(buf, call->keys[i]);
        M_PutText(buf, ":");
        if (!M_RenderValue(ctx, buf, &call->items[i], nullptr)) {
            return false;
        }
    }
    M_PutText(buf, "}");
    return true;
}

// Writes a value as JSON5. A call with one unnamed argument, such as
// static3d(37), becomes {static3d:37}; any other call becomes an object whose
// kind is the name of the call.
static bool M_RenderValue(
    M_CTX *const ctx, M_BUF *const buf, const MOD_VALUE *const value,
    const char *const kind)
{
    switch (value->type) {
    case MOD_VALUE_INT:
        M_PutNumber(buf, value->number);
        return true;
    case MOD_VALUE_STRING:
    case MOD_VALUE_NAME:
        if (strpbrk(value->text, "\\\"") != nullptr) {
            return M_Fail(ctx, "bad text %s", value->text);
        }
        M_PutText(buf, "\"");
        M_PutText(buf, value->text);
        M_PutText(buf, "\"");
        return true;
    case MOD_VALUE_LIST:
        M_PutText(buf, "[");
        for (int32_t i = 0; i < value->count; i++) {
            if (i > 0) {
                M_PutText(buf, ",");
            }
            if (!M_RenderValue(ctx, buf, &value->items[i], nullptr)) {
                return false;
            }
        }
        M_PutText(buf, "]");
        return true;
    case MOD_VALUE_CALL:
        if (value->count == 1 && value->keys[0] == nullptr) {
            M_PutText(buf, "{");
            M_PutText(buf, value->text);
            M_PutText(buf, ":");
            const bool ok = M_RenderValue(ctx, buf, &value->items[0], nullptr);
            M_PutText(buf, "}");
            return ok;
        }
        return M_RenderFields(
            ctx, buf, value, kind != nullptr ? kind : value->text);
    }
    return false;
}

// Writes the records of a set_ps1_semi_transparent call that names a file: the
// room index and face index as unsigned 16-bit numbers around the face type as
// an 8-bit one, for each face.
static bool M_RenderBlendFile(
    M_CTX *const ctx, M_BUF *const buf, const char *const rel,
    bool *const first)
{
    char *data = nullptr;
    size_t size = 0;
    if (!M_LoadFile(ctx, rel, &data, &size) || size % 5 != 0) {
        Memory_Free(data);
        return M_Fail(ctx, "cannot read the faces of %s", rel);
    }
    for (size_t i = 0; i < size; i += 5) {
        const uint8_t *const p = (const uint8_t *)data + i;
        if (!*first) {
            M_PutText(buf, ",");
        }
        *first = false;
        M_PutText(buf, "{kind:\"set_ps1_semi_transparent\",room_index:");
        M_PutNumber(buf, p[0] | (p[1] << 8));
        M_PutText(buf, ",face_type:");
        M_PutNumber(buf, p[2]);
        M_PutText(buf, ",target_index:");
        M_PutNumber(buf, p[3] | (p[4] << 8));
        M_PutText(buf, ",semi_transparent:1}");
    }
    Memory_Free(data);
    return true;
}

// Returns the size in bytes of a fixed-width integer type, or 0 for any other.
static size_t M_IntegerSize(const INJECT2_TYPE type)
{
    switch (type) {
    case INJECT2_U8:
    case INJECT2_S8:
        return 1;
    case INJECT2_U16:
    case INJECT2_S16:
        return 2;
    case INJECT2_U32:
    case INJECT2_S32:
        return 4;
    default:
        return 0;
    }
}

// Returns the size in bytes of a record made of integers and of small records
// of integers, or 0 for any other record.
static size_t M_RecordFileSize(const M_RECORD *const record)
{
    if (record->case_count != 0) {
        return 0;
    }
    size_t total = 0;
    for (int32_t i = 0; i < record->field_count; i++) {
        const M_FIELD *const field = &record->fields[i];
        size_t size = 0;
        if (field->array != INJECT2_ARRAY_NONE) {
            return 0;
        } else if (field->type == INJECT2_RECORD) {
            size = M_RecordFileSize(field->record);
        } else {
            size = M_IntegerSize(field->type);
        }
        if (size == 0) {
            return 0;
        }
        total += size;
    }
    return total;
}

// Writes one record of a file as an object, or as an array when the record is
// a small fixed one such as a colour.
static void M_RenderRecordBytes(
    M_BUF *const buf, const M_RECORD *const record, const uint8_t **const p)
{
    M_PutText(buf, record->is_struct ? "[" : "{");
    for (int32_t i = 0; i < record->field_count; i++) {
        const M_FIELD *const field = &record->fields[i];
        M_PutText(buf, i > 0 ? "," : "");
        if (!record->is_struct) {
            M_PutText(buf, field->name);
            M_PutText(buf, ":");
        }
        if (field->type == INJECT2_RECORD) {
            M_RenderRecordBytes(buf, field->record, p);
            continue;
        }
        const size_t width = M_IntegerSize(field->type);
        uint32_t raw = 0;
        for (size_t k = 0; k < width; k++) {
            raw |= (uint32_t)(*p)[k] << (8 * k);
        }
        *p += width;
        int64_t value = raw;
        if (field->type == INJECT2_S8) {
            value = (int8_t)raw;
        } else if (field->type == INJECT2_S16) {
            value = (int16_t)raw;
        } else if (field->type == INJECT2_S32) {
            value = (int32_t)raw;
        }
        M_PutNumber(buf, value);
    }
    M_PutText(buf, record->is_struct ? "]" : "}");
}

// Writes the records of a call that names a file, such as
// cinematic_frame("frames.bin"). The file holds the fields of each record in
// order as little-endian integers, with nothing around them. Only records
// made of integers can be read this way, and so can lists of 32-bit words such
// as demo_data.
static bool M_RenderRecordFile(
    M_CTX *const ctx, M_BUF *const buf, const char *const block_name,
    const char *const rel, bool *const first)
{
    const INJECT2_BLOCK *const block = M_FindBlock(block_name);
    const bool is_list =
        block != nullptr && block->special == INJECT2_SPECIAL_U32_LIST;
    size_t record_size = 0;
    if (is_list) {
        record_size = sizeof(uint32_t);
    } else if (block != nullptr && block->special == INJECT2_SPECIAL_NONE) {
        record_size = M_RecordFileSize(block->record);
    }
    if (record_size == 0) {
        return M_Fail(ctx, "%s cannot be read from a file", block_name);
    }

    char *data = nullptr;
    size_t size = 0;
    if (!M_LoadFile(ctx, rel, &data, &size) || size % record_size != 0) {
        Memory_Free(data);
        return M_Fail(ctx, "cannot read the records of %s", rel);
    }
    const uint8_t *p = (const uint8_t *)data;
    for (size_t i = 0; i < size; i += record_size) {
        if (!*first) {
            M_PutText(buf, ",");
        }
        *first = false;
        if (is_list) {
            M_PutNumber(
                buf,
                (int64_t)(p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16
                          | (uint32_t)p[3] << 24));
            p += record_size;
        } else {
            M_RenderRecordBytes(buf, block->record, &p);
        }
    }
    Memory_Free(data);
    return true;
}

// A name with a namespace that has no slot in the catalog is minted when the
// mod is injected, so it is written as a symbol of the file.
static bool M_IsMinted(const CATALOG_CONTEXT context, const MOD_ARG *const arg)
{
    if (arg == nullptr || arg->text == nullptr
        || strchr(arg->text, ':') == nullptr) {
        return false;
    }
    const CATALOG_ID id = Catalog_KeyToID(context, arg->text, NO_CATALOG_ID);
    return id == NO_CATALOG_ID || Catalog_IDToSlot(context, id, -1) < 0;
}

// Adds a sample to the list, or joins it to the entry before it when that one
// has the same id and values.
static bool M_AddSample(
    M_CTX *const ctx, M_SAMPLES *const list, const int32_t line,
    const int32_t id, const int64_t params[5], const char *const file)
{
    if (list->count > 0 && id == list->last_id) {
        if (memcmp(params, list->last_params, sizeof(list->last_params)) != 0) {
            return M_Fail(
                ctx, "line %d: sample %d repeats with other values", line, id);
        }
        // Drops the closing "]}," of the previous entry.
        const size_t length = strlen(list->text);
        list->text[length - 3] = '\0';
        char *const entry = String_Format(
            "%s,{kind:\"inline\",wav_data:\"%s\"}]},", list->text, file);
        Memory_Free(list->text);
        list->text = entry;
        return true;
    }
    char *const entry = String_Format(
        "%s{id:%d,volume:%lld,chance:%lld,pitch:%lld,range:%lld,"
        "characteristics:%lld,samples:[{kind:\"inline\","
        "wav_data:\"%s\"}]},",
        list->text, id, (long long)params[0], (long long)params[1],
        (long long)params[2], (long long)params[3], (long long)params[4], file);
    Memory_Free(list->text);
    list->text = entry;
    list->last_id = id;
    memcpy(list->last_params, params, sizeof(list->last_params));
    list->count++;
    return true;
}

static const MOD_VALUE *M_GetField(
    const MOD_VALUE *const record, const char *const name)
{
    for (int32_t i = 0; i < record->count; i++) {
        if (record->keys[i] != nullptr && strcmp(record->keys[i], name) == 0) {
            return &record->items[i];
        }
    }
    return nullptr;
}

static bool M_GetInt(
    M_CTX *const ctx, const MOD_VALUE *const record, const char *const name,
    const bool required, int64_t *const out)
{
    const MOD_VALUE *const value = M_GetField(record, name);
    *out = 0;
    if (value == nullptr) {
        return !required || M_Fail(ctx, "%s is missing", name);
    }
    if (value->type != MOD_VALUE_INT) {
        return M_Fail(ctx, "%s: expected a number", name);
    }
    *out = value->number;
    return true;
}

// Writes the records of an animation command. Each call becomes the 16-bit
// words that the command holds in the level: the type, then its payload.
static bool M_RenderAnimCommand(
    M_CTX *const ctx, M_BUF *const buf, const char *const kind,
    const MOD_VALUE *const record, bool *const first)
{
    int64_t words[4] = {};
    int32_t count = 0;
    bool ok = true;
    if (strcmp(kind, "move_origin") == 0) {
        ok = M_GetInt(ctx, record, "x", true, &words[1])
            && M_GetInt(ctx, record, "y", true, &words[2])
            && M_GetInt(ctx, record, "z", true, &words[3]);
        words[0] = 1;
        count = 4;
    } else if (strcmp(kind, "jump_velocity") == 0) {
        ok = M_GetInt(ctx, record, "fall_speed", true, &words[1])
            && M_GetInt(ctx, record, "speed", true, &words[2]);
        words[0] = 2;
        count = 3;
    } else if (strcmp(kind, "attack_ready") == 0) {
        words[0] = 3;
        count = 1;
    } else if (strcmp(kind, "deactivate") == 0) {
        words[0] = 4;
        count = 1;
    } else {
        int64_t effect_num = 0;
        int64_t fx_type = 0;
        int64_t environment = 0;
        ok = M_GetInt(ctx, record, "frame_num", true, &words[1])
            && M_GetInt(ctx, record, "effect_num", true, &effect_num)
            && M_GetInt(ctx, record, "fx_type", false, &fx_type);
        const MOD_VALUE *const name = M_GetField(record, "environment");
        if (ok && name != nullptr) {
            if (name->type != MOD_VALUE_NAME) {
                ok = M_Fail(ctx, "environment: expected all, land or water");
            } else if (strcmp(name->text, "land") == 0) {
                environment = 1;
            } else if (strcmp(name->text, "water") == 0) {
                environment = 2;
            } else if (strcmp(name->text, "all") != 0) {
                ok = M_Fail(ctx, "environment: unknown %s", name->text);
            }
        }
        words[0] = strcmp(kind, "sound_fx") == 0 ? 5 : 6;
        words[2] = effect_num | (environment << 14) | fx_type;
        count = 3;
    }
    for (int32_t i = 0; ok && i < count; i++) {
        if (!*first) {
            M_PutText(buf, ",");
        }
        *first = false;
        M_PutText(buf, "{value:");
        M_PutNumber(buf, words[i]);
        M_PutText(buf, "}");
    }
    return ok;
}

// Closes the animation that the last anim_frame call began, and the model
// that holds it.
static void M_FlushFrames(M_FRAME_RUN *const run)
{
    if (run->block != nullptr) {
        M_PutText(&run->block->records, "]}]}");
        run->block = nullptr;
    }
}

static void M_PutFrameWord(M_FRAME_RUN *const run, const int64_t word)
{
    if (run->word_count++ > 0) {
        M_PutText(&run->block->records, ",");
    }
    M_PutNumber(&run->block->records, word);
}

// Appends the numbers of a list argument to the frames of the open animation.
// A count of -1 accepts any length.
static bool M_PutFrameWords(
    M_CTX *const ctx, M_FRAME_RUN *const run, const MOD_VALUE *const record,
    const char *const name, const int32_t count)
{
    const MOD_VALUE *const list = M_GetField(record, name);
    if (list == nullptr || list->type != MOD_VALUE_LIST
        || (count >= 0 && list->count != count)) {
        return M_Fail(ctx, "%s: expected a list of numbers", name);
    }
    for (int32_t i = 0; i < list->count; i++) {
        if (list->items[i].type != MOD_VALUE_INT) {
            return M_Fail(ctx, "%s: expected a number", name);
        }
        M_PutFrameWord(run, list->items[i].number);
    }
    return true;
}

// Writes one keyframe of an animation. Calls for one animation follow each
// other, and their frames join into one entry of frame_replace. mesh_count is
// for TR1 only, whose frames hold the number of meshes before the rotations.
static bool M_RenderAnimFrame(
    M_CTX *const ctx, M_BLOCK_TEXT *const block, M_FRAME_RUN *const run,
    const MOD_VALUE *const record)
{
    int64_t model_id = 0;
    int64_t anim_id = 0;
    int64_t mesh_count = 0;
    if (!M_GetInt(ctx, record, "model_id", true, &model_id)
        || !M_GetInt(ctx, record, "anim_id", true, &anim_id)
        || !M_GetInt(ctx, record, "mesh_count", false, &mesh_count)) {
        return false;
    }
    if (run->block != block || run->model_id != model_id) {
        M_FlushFrames(run);
        char *const text = String_Format(
            "%s{model_id:%lld,anims:[{anim_id:%lld,frames:[",
            block->first ? "" : ",", (long long)model_id, (long long)anim_id);
        M_PutText(&block->records, text);
        Memory_Free(text);
    } else if (run->anim_id != anim_id) {
        char *const text =
            String_Format("]},{anim_id:%lld,frames:[", (long long)anim_id);
        M_PutText(&block->records, text);
        Memory_Free(text);
    }
    if (run->block != block || run->model_id != model_id
        || run->anim_id != anim_id) {
        run->word_count = 0;
    }
    block->first = false;
    run->block = block;
    run->model_id = model_id;
    run->anim_id = anim_id;
    if (!M_PutFrameWords(ctx, run, record, "bounds", 6)
        || !M_PutFrameWords(ctx, run, record, "offset", 3)) {
        return false;
    }
    if (M_GetField(record, "mesh_count") != nullptr) {
        M_PutFrameWord(run, mesh_count);
    }
    return M_PutFrameWords(ctx, run, record, "mesh_rots", -1);
}

// Writes the blocks that the calls from..to of a mod.txt name. The calls become
// a JSON array of blocks, which M_EncodeChunks writes. has_content tells
// whether a chunk was written.
static bool M_EncodeManifest(
    M_CTX *const ctx, M_BUF *const out, const MOD_MANIFEST *const manifest,
    const int32_t from, const int32_t to, bool *const has_content)
{
    const char *wad_file = nullptr;
    M_SAMPLES samples = { .text = Memory_DupStr("") };
    M_SAMPLES named_samples = { .text = Memory_DupStr("") };
    M_BUF symbols = {};
    int32_t symbol_sample_count = 0;
    const char *last_symbol = nullptr;
    INJECT2_WAD2_SLOT *slots = Memory_Alloc(
        sizeof(*slots) * (size_t)(manifest->count > 0 ? manifest->count : 1));
    int32_t slot_count = 0;
    M_BLOCK_TEXT *blocks = Memory_Alloc(
        sizeof(*blocks) * (size_t)(manifest->count > 0 ? manifest->count : 1));
    int32_t block_count = 0;
    M_FRAME_RUN frames = {};
    bool ok = true;

    for (int32_t i = from; ok && i < to; i++) {
        const MOD_CALL *const call = &manifest->calls[i];
        if (call->verb != MOD_VERB_RECORD || call->kind == nullptr
            || strcmp(call->block, "frame_replace") != 0) {
            M_FlushFrames(&frames);
        }
        if (call->verb == MOD_VERB_RECORD) {
            M_BLOCK_TEXT *block = nullptr;
            for (int32_t j = 0; j < block_count; j++) {
                if (strcmp(blocks[j].name, call->block) == 0) {
                    block = &blocks[j];
                }
            }
            if (block == nullptr) {
                block = &blocks[block_count++];
                *block = (M_BLOCK_TEXT) {
                    .name = Memory_DupStr(call->block),
                    .first = true,
                };
            }
            const MOD_VALUE *const record = &call->record;
            if (call->kind != nullptr
                && strcmp(call->block, "anim_commands") == 0) {
                ok = M_RenderAnimCommand(
                    ctx, &block->records, call->kind, record, &block->first);
            } else if (
                call->kind != nullptr
                && strcmp(call->block, "frame_replace") == 0) {
                ok = M_RenderAnimFrame(ctx, block, &frames, record);
            } else if (
                call->kind != nullptr
                && strcmp(call->kind, "set_ps1_semi_transparent") == 0
                && record->count == 1 && record->keys[0] == nullptr
                && record->items[0].type == MOD_VALUE_STRING) {
                ok = M_RenderBlendFile(
                    ctx, &block->records, record->items[0].text, &block->first);
            } else if (
                call->kind == nullptr && record->count == 1
                && record->keys[0] == nullptr
                && record->items[0].type == MOD_VALUE_STRING) {
                ok = M_RenderRecordFile(
                    ctx, &block->records, call->block, record->items[0].text,
                    &block->first);
            } else {
                if (!block->first) {
                    M_PutText(&block->records, ",");
                }
                block->first = false;
                ok = M_RenderFields(ctx, &block->records, record, call->kind);
            }
            if (!ok) {
                M_Fail(ctx, "line %d", call->line);
            }
        } else if (
            call->verb == MOD_VERB_INSERT || call->verb == MOD_VERB_APPEND
            || call->verb == MOD_VERB_STATIC
            || call->verb == MOD_VERB_SPRITE_SEQUENCE) {
            const char *const file = Mod_Call_Get(call, "file")->text;
            if (wad_file != nullptr && strcmp(wad_file, file) != 0) {
                ok = M_Fail(ctx, "a mod can read only one wad2 file");
                break;
            }
            wad_file = file;
            const int32_t slot = (int32_t)Mod_Call_Get(call, "slot")->number;
            int32_t target = slot;
            const MOD_ARG *const as = Mod_Call_Get(call, "as");
            const bool minted = M_IsMinted(CATALOG_OBJECTS, as);
            if (minted) {
                char *const entry = String_Format(
                    "{context:0,slot:%d,name:\"%s\",flags:0},", slot, as->text);
                M_PutText(&symbols, entry);
                Memory_Free(entry);
            } else if (as != nullptr) {
                ok = M_ResolveSlot(ctx, as, CATALOG_OBJECTS, &target);
            }
            INJECT2_WAD2_KIND kind = INJECT2_WAD2_MOVEABLE;
            if (call->verb == MOD_VERB_STATIC) {
                kind = INJECT2_WAD2_STATIC;
                target = as != nullptr ? (int32_t)as->number : slot;
            } else if (call->verb == MOD_VERB_SPRITE_SEQUENCE) {
                kind = INJECT2_WAD2_SPRITE_SEQUENCE;
                const MOD_ARG *const type = Mod_Call_Get(call, "kind");
                if (type != nullptr && strcmp(type->text, "static2d") == 0) {
                    kind = INJECT2_WAD2_SPRITE_SEQUENCE_2D;
                } else if (
                    type != nullptr && strcmp(type->text, "object") != 0) {
                    ok = M_Fail(
                        ctx, "line %d: unknown kind %s", call->line,
                        type->text);
                }
            }
            slots[slot_count++] =
                (INJECT2_WAD2_SLOT) { .kind = kind,
                                      .slot = slot,
                                      .target = target,
                                      .insert = call->verb == MOD_VERB_INSERT,
                                      .symbol = minted };
        } else if (call->verb == MOD_VERB_SAMPLE) {
            const char *const file = Mod_Call_Get(call, "file")->text;
            const MOD_ARG *const name = Mod_Call_Get(call, "id");
            const bool minted = M_IsMinted(CATALOG_SAMPLES, name);
            int32_t id = 0;
            if (minted) {
                if (last_symbol != nullptr
                    && strcmp(last_symbol, name->text) == 0) {
                    id = named_samples.last_id;
                } else {
                    id = symbol_sample_count++;
                    last_symbol = name->text;
                    char *const entry = String_Format(
                        "{context:2,slot:%d,name:\"%s\",flags:0},", id,
                        name->text);
                    M_PutText(&symbols, entry);
                    Memory_Free(entry);
                }
            } else {
                ok = M_ResolveSlot(ctx, name, CATALOG_SAMPLES, &id);
            }
            if (ok && (strpbrk(file, "\\\"") != nullptr)) {
                ok = M_Fail(ctx, "line %d: bad file name", call->line);
            }
            const int64_t params[5] = {
                Mod_Call_Get(call, "volume")->number,
                Mod_Call_Get(call, "chance")->number,
                Mod_Call_Get(call, "pitch")->number,
                Mod_Call_Get(call, "range")->number,
                Mod_Call_Get(call, "characteristics")->number,
            };
            if (ok) {
                ok = M_AddSample(
                    ctx, minted ? &named_samples : &samples, call->line, id,
                    params, file);
            }
        }
    }
    if (ok && wad_file != nullptr && strpbrk(wad_file, "\\\"") != nullptr) {
        ok = M_Fail(ctx, "bad file name");
    }

    JSON_VALUE *root = nullptr;
    M_FlushFrames(&frames);
    if (ok) {
        M_BUF text = {};
        M_PutText(&text, "[");
        if (symbols.size > 0) {
            M_PutText(&text, "{symbols:[");
            M_PutBuf(&text, &symbols);
            M_PutText(&text, "]},");
        }
        if (wad_file != nullptr) {
            M_PutText(&text, "{wad2:\"");
            M_PutText(&text, wad_file);
            M_PutText(&text, "\"},");
        }
        for (int32_t j = 0; j < block_count; j++) {
            M_PutText(&text, "{");
            M_PutText(&text, blocks[j].name);
            M_PutText(&text, ":[");
            M_PutBuf(&text, &blocks[j].records);
            M_PutText(&text, "]},");
        }
        if (samples.text[0] != '\0') {
            M_PutText(&text, "{sample_infos:[");
            M_PutText(&text, samples.text);
            M_PutText(&text, "]},");
        }
        if (named_samples.text[0] != '\0') {
            M_PutText(&text, "{named_sample_infos:[");
            M_PutText(&text, named_samples.text);
            M_PutText(&text, "]},");
        }
        M_PutText(&text, "]");
        JSON_PARSE_RESULT pr = {};
        root = JSON_ParseEx(
            (const char *)text.data, text.size, JSON_PARSE_FLAGS_ALLOW_JSON5,
            nullptr, nullptr, &pr);
        if (root == nullptr) {
            ok = M_Fail(ctx, "the blocks of the mod could not be built");
        }
        M_Free(&text);
    }
    if (ok) {
        ctx->slots = slots;
        ctx->slot_count = slot_count;
        const size_t before = out->size;
        ok = M_EncodeChunks(ctx, out, JSON_ValueAsArray(root));
        ctx->slots = nullptr;
        ctx->slot_count = 0;
        uint32_t chunk_count = 0;
        if (ok) {
            memcpy(&chunk_count, out->data + before, 4);
        }
        *has_content = chunk_count > 0;
    }
    if (root != nullptr) {
        JSON_ValueFree(root);
    }
    for (int32_t j = 0; j < block_count; j++) {
        Memory_Free(blocks[j].name);
        M_Free(&blocks[j].records);
    }
    Memory_Free(blocks);
    Memory_Free(slots);
    Memory_Free(samples.text);
    Memory_Free(named_samples.text);
    M_Free(&symbols);
    return ok;
}

static RESULT M_ReadInclude(
    void *const user, const char *const name, char **const text)
{
    char *data = nullptr;
    size_t size = 0;
    if (!M_LoadFile(user, name, &data, &size)) {
        return ERR;
    }
    *text = Memory_Alloc(size + 1);
    memcpy(*text, data, size);
    Memory_Free(data);
    return OK;
}

static void M_AddPayload(
    M_PAYLOADS *const payloads, const int32_t file_type, M_BUF *const buf,
    const char *const level, const char *const requires, const char *const when)
{
    payloads->items = Memory_Realloc(
        payloads->items,
        sizeof(INJECT2_PAYLOAD) * (size_t)(payloads->count + 1));
    payloads->items[payloads->count++] = (INJECT2_PAYLOAD) {
        .file_type = file_type,
        .data = buf->data,
        .size = buf->size,
        .level = level != nullptr ? Memory_DupStr(level) : nullptr,
        .requires = requires != nullptr ? Memory_DupStr(requires) : nullptr,
        .when = when != nullptr ? Memory_DupStr(when) : nullptr,
    };
    *buf = (M_BUF) {};
}

static int32_t M_FindFileType(const char *const name)
{
    for (int32_t i = 0; g_Inject2FileTypes[i] != nullptr; i++) {
        if (strcmp(g_Inject2FileTypes[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

// Compiles the mod.txt of the mod. The calls before the first level header make
// one payload that always applies. Each run of level headers, with the calls
// that follow it, makes one payload for each level file that the headers name,
// which applies when the structure hash of the level is one of theirs.
static bool M_CompileManifest(
    M_CTX *const ctx, M_PAYLOADS *const payloads, const char *const path)
{
    char *text = nullptr;
    size_t size = 0;
    if (!M_LoadFile(ctx, "mod.txt", &text, &size)) {
        return M_Fail(ctx, "cannot read %s/mod.txt", path);
    }
    char *const terminated = Memory_Alloc(size + 1);
    memcpy(terminated, text, size);
    Memory_FreePointer(&text);

    MOD_MANIFEST manifest = {};
    const RESULT parsed = Mod_Manifest_ParseWithIncludes(
        terminated, "mod.txt", M_ReadInclude, ctx, &manifest);
    bool ok = IS_OK(parsed);
    if (!ok) {
        M_Fail(ctx, "%s/%s", path, parsed.msg);
        IGNORE(parsed);
    }
    Memory_Free(terminated);

    char *requires = nullptr;
    const char *when = nullptr;
    char *unless = nullptr;
    for (int32_t k = 0; ok && k < manifest.count; k++) {
        if (manifest.calls[k].verb == MOD_VERB_WHEN) {
            when = Mod_Call_Get(&manifest.calls[k], "option")->text;
        } else if (manifest.calls[k].verb == MOD_VERB_UNLESS) {
            Memory_Free(unless);
            unless = String_Format(
                "!%s", Mod_Call_Get(&manifest.calls[k], "option")->text);
            when = unless;
        }
        if (manifest.calls[k].verb != MOD_VERB_REQUIRES) {
            continue;
        }
        const char *const id = Mod_Call_Get(&manifest.calls[k], "id")->text;
        char *const joined = requires == nullptr
            ? Memory_DupStr(id)
            : String_Format("%s\n%s", requires, id);
        Memory_Free(requires);
        requires = joined;
    }

    int32_t i = 0;
    while (ok && i <= manifest.count) {
        int32_t header_end = i;
        while (header_end < manifest.count
               && manifest.calls[header_end].verb == MOD_VERB_LEVEL) {
            header_end++;
        }
        int32_t end = header_end;
        while (end < manifest.count
               && manifest.calls[end].verb != MOD_VERB_LEVEL) {
            end++;
        }

        if (header_end == i) {
            // Content before any header applies to every level.
            M_BUF buf = {};
            M_PutU32(&buf, 0);
            bool has_content = false;
            ok = M_EncodeManifest(ctx, &buf, &manifest, i, end, &has_content);
            if (ok && has_content) {
                M_AddPayload(
                    payloads, M_FindFileType("general"), &buf, nullptr,
                    requires, when);
            }
            M_Free(&buf);
        }

        for (int32_t h = i; ok && h < header_end; h++) {
            const char *const file =
                Mod_Call_Get(&manifest.calls[h], "file")->text;
            bool seen = false;
            for (int32_t k = i; k < h; k++) {
                seen |=
                    strcmp(Mod_Call_Get(&manifest.calls[k], "file")->text, file)
                    == 0;
            }
            if (seen) {
                continue;
            }
            M_BUF buf = {};
            int32_t hashes = 0;
            for (int32_t k = h; ok && k < header_end; k++) {
                const MOD_CALL *const header = &manifest.calls[k];
                if (strcmp(Mod_Call_Get(header, "file")->text, file) != 0) {
                    continue;
                }
                hashes++;
            }
            if (ok) {
                // One test: the structure hash is one of those listed.
                M_PutU32(&buf, 1);
                M_PutU32(&buf, M_TEST_STRUCTURE_HASH);
                M_PutU32(&buf, 1);
                M_PutU32(&buf, 4 + 8 * (uint32_t)hashes);
                M_PutU32(&buf, (uint32_t)hashes);
                for (int32_t k = h; k < header_end; k++) {
                    const MOD_CALL *const header = &manifest.calls[k];
                    if (strcmp(Mod_Call_Get(header, "file")->text, file) == 0) {
                        const uint64_t hash =
                            (uint64_t)Mod_Call_Get(header, "hash")->number;
                        M_PutU32(&buf, (uint32_t)hash);
                        M_PutU32(&buf, (uint32_t)(hash >> 32));
                    }
                }
                bool has_content = false;
                ok = M_EncodeManifest(
                    ctx, &buf, &manifest, header_end, end, &has_content);
                if (ok && has_content) {
                    M_AddPayload(
                        payloads, M_FindFileType("general"), &buf, file,
                        requires, when);
                }
            }
            M_Free(&buf);
        }
        if (end == i) {
            break;
        }
        i = end;
    }
    Mod_Manifest_Free(&manifest);
    Memory_Free(requires);
    Memory_Free(unless);
    return ok;
}

static uint64_t M_HashRecord(
    uint64_t hash, const M_RECORD *const record, const M_RECORD **const seen,
    int32_t *const seen_count)
{
    if (record == nullptr) {
        return hash;
    }
    for (int32_t i = 0; i < *seen_count; i++) {
        if (seen[i] == record) {
            return Hash_FNV1a64_UpdateU32(hash, (uint32_t)i);
        }
    }
    if (*seen_count < M_MAX_HASHED_RECORDS) {
        seen[(*seen_count)++] = record;
    }
    hash = Hash_FNV1a64_UpdateString(hash, record->name);
    hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)record->discriminator_type);
    hash = Hash_FNV1a64_UpdateU32(hash, record->is_struct ? 1 : 0);
    for (int32_t i = 0; i < record->field_count; i++) {
        const M_FIELD *const field = &record->fields[i];
        hash = Hash_FNV1a64_UpdateString(hash, field->name);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)field->type);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)field->array);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)field->count_type);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)field->fixed_count);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)field->sidecar);
        hash = M_HashRecord(hash, field->record, seen, seen_count);
    }
    for (int32_t i = 0; i < record->case_count; i++) {
        const M_CASE *const kase = &record->cases[i];
        hash = Hash_FNV1a64_UpdateString(hash, kase->name);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)kase->discriminator);
        hash = M_HashRecord(hash, kase->record, seen, seen_count);
    }
    return hash;
}

uint64_t Inject2_Compile_GetVersion(void)
{
    const M_RECORD *seen[M_MAX_HASHED_RECORDS];
    int32_t seen_count = 0;
    uint64_t hash = Hash_FNV1a64_Init();
    for (const INJECT2_BLOCK *b = g_Inject2Blocks; b->chunk_type >= 0; b++) {
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)b->chunk_type);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)b->block_type);
        hash = Hash_FNV1a64_UpdateString(hash, b->name);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)b->special);
        hash = M_HashRecord(hash, b->record, seen, &seen_count);
    }
    for (const INJECT2_TEST *t = g_Inject2Tests; t->test_type >= 0; t++) {
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)t->test_type);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)t->version);
        hash = Hash_FNV1a64_UpdateString(hash, t->name);
        hash = M_HashRecord(hash, t->record, seen, &seen_count);
    }
    for (const INJECT2_CHUNK *c = g_Inject2Chunks; c->chunk_type >= 0; c++) {
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)c->chunk_type);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)c->version);
    }
    for (int32_t i = 0; g_Inject2FileTypes[i] != nullptr; i++) {
        hash = Hash_FNV1a64_UpdateString(hash, g_Inject2FileTypes[i]);
    }
    hash = Hash_FNV1a64_UpdateU64(hash, Inject2_Compile_GetSourceHash());
    return hash;
}

RESULT Inject2_Compile(
    const char *const path, INJECT2_PAYLOAD **const out, int32_t *const count,
    char **const error)
{
    *out = nullptr;
    *count = 0;
    M_CTX *const ctx = Memory_Alloc(sizeof(M_CTX));
    ctx->dir = path;

    M_PAYLOADS payloads = {};
    bool ok = true;

    const size_t path_len = strlen(path);
    if (path_len > 4 && strcmp(path + path_len - 4, ".zip") == 0) {
        char *zip_data = nullptr;
        size_t zip_size = 0;
        if (!IS_OK(FS_Load(path, &zip_data, &zip_size))
            || !IS_OK(Zip_OpenMemory(zip_data, zip_size, &ctx->zip))) {
            ok = M_Fail(ctx, "cannot open %s", path);
        }
    }
    ok = ok && M_CompileManifest(ctx, &payloads, path);

    if (ok) {
        *out = payloads.items;
        *count = payloads.count;
    } else {
        Inject2_FreePayloads(payloads.items, payloads.count);
        if (error != nullptr) {
            *error = ctx->error;
            ctx->error = nullptr;
        }
    }

    Memory_FreePointer(&ctx->error);
    Zip_Close(ctx->zip);
    Memory_Free(ctx);
    return ok ? OK : ERR;
}

void Inject2_FreePayloads(INJECT2_PAYLOAD *const payloads, const int32_t count)
{
    for (int32_t i = 0; i < count; i++) {
        Memory_FreePointer(&payloads[i].data);
        Memory_FreePointer(&payloads[i].level);
        Memory_FreePointer(&payloads[i].requires);
        Memory_FreePointer(&payloads[i].when);
    }
    Memory_Free(payloads);
}
