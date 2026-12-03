#include <trx/game/inject2/compile.h>

#include <trx/av/image.h>
#include <trx/core/file.h>
#include <trx/core/filesystem.h>
#include <trx/core/hash.h>
#include <trx/core/json.h>
#include <trx/core/memory.h>
#include <trx/core/strings.h>
#include <trx/core/utils.h>
#include <trx/core/vector.h>
#include <trx/game/catalog/manager.h>
#include <trx/game/inject/canonical.h>
#include <trx/game/inject2/layout.h>
#include <trx/game/inject2/manifest.h>
#include <trx/game/inject2/wad2.h>
#include <trx/game/inject2/zip.h>

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M_MAX_SYMBOLS 1024
#define M_TEST_STRUCTURE_HASH 5
#define M_MAX_HASHED_RECORDS 512
#define M_CALL_KEY "_call"

typedef struct {
    uint8_t *data;
    size_t size;
    size_t capacity;
} M_BUF;

typedef struct {
    int32_t context;
    int32_t slot;
    char *name;
} M_SYMBOL;

// A name that the mod mints. payload is the number of the last payload whose
// symbol table lists the name.
typedef struct {
    int32_t context;
    int32_t slot;
    char *name;
    int32_t payload;
} M_NAME;

// The paths of the files that a compile tried to read, one on each line.
typedef struct {
    M_BUF text;
} M_INPUTS;

typedef struct {
    const char *dir;
    ZIP *zip;
    // Gets the files that the compile reads, or nullptr.
    M_INPUTS *inputs;
    // The symbol table of the payload that is compiling.
    M_SYMBOL symbols[M_MAX_SYMBOLS];
    int32_t symbol_count;
    // The names that the payloads so far mint, which later payloads can use.
    M_NAME names[M_MAX_SYMBOLS];
    int32_t name_count;
    int32_t payload;
    const INJECT2_WAD2_SLOT *slots;
    int32_t slot_count;
    // The call that is compiling, which the first error names.
    const MOD_MANIFEST *manifest;
    const MOD_CALL *call;
    char *id;
    // The game whose calls are compiled.
    int32_t game;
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

typedef struct {
    // The gates of a call as written, and sorted to compare them.
    char *text;
    char *key;
} M_GATES;

typedef struct {
    const char *kind;
    const char *list;
    const char *field;
} M_FACE_LIST;

typedef struct {
    int64_t room;
    int32_t num_vertices;
    int32_t num_quads;
    int32_t num_triangles;
    int32_t num_sprites;
    int32_t num_static3ds;
} M_ROOM_GROWTH;

// The room calls that take a list of faces and write one record per face.
static const char *const m_FaceTypes[] = {
    "textured_quad",
    "textured_triangle",
    "coloured_quad",
    "coloured_triangle",
};

static MOD_VALUE m_ZeroCentre[] = {
    { .type = MOD_VALUE_INT },
    { .type = MOD_VALUE_INT },
    { .type = MOD_VALUE_INT },
};

// The arguments that mesh_edit takes when a call leaves them out.
static const char *const m_MeshEditKeys[] = {
    "centre", "coll_radius", "face_edits", "vertex_edits", "face_effects",
};
static const MOD_VALUE m_MeshEditDefaults[] = {
    { .type = MOD_VALUE_LIST, .count = 3, .items = m_ZeroCentre },
    { .type = MOD_VALUE_INT },
    { .type = MOD_VALUE_LIST },
    { .type = MOD_VALUE_LIST },
    { .type = MOD_VALUE_LIST },
};

static const M_FACE_LIST m_FaceLists[] = {
    { "set_ps1_semi_transparent", "faces", "face" },
    { "set_double_sided", "faces", "face" },
    { "rotate_face", "faces", "face" },
    { "reface", "target_faces", "target_face" },
};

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
        ctx->error = ctx->call != nullptr
            ? String_Format(
                  "%s:%d:%d: %s", ctx->call->file, ctx->call->line,
                  ctx->call->column, text)
            : String_Format("%s: %s", ctx->id, text);
    }
    return false;
}

static void M_AddInput(const M_CTX *const ctx, const char *const path)
{
    if (ctx->inputs == nullptr) {
        return;
    }
    M_BUF *const text = &ctx->inputs->text;
    const size_t length = strlen(path);
    for (size_t at = 0; at < text->size;) {
        const uint8_t *const end =
            memchr(text->data + at, '\n', text->size - at);
        const size_t line = (size_t)(end - (text->data + at));
        if (line == length && memcmp(text->data + at, path, length) == 0) {
            return;
        }
        at += line + 1;
    }
    M_Put(text, path, length);
    M_Put(text, "\n", 1);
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
    M_AddInput(ctx, path);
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

static bool M_HasField(const M_RECORD *const record, const char *const name)
{
    for (int32_t i = 0; record != nullptr && i < record->field_count; i++) {
        if (strcmp(record->fields[i].name, name) == 0) {
            return true;
        }
    }
    return false;
}

static bool M_CheckKeys(
    M_CTX *const ctx, const M_RECORD *const record,
    const M_RECORD *const kind_record, const JSON_OBJECT *const obj)
{
    for (const JSON_OBJECT_ELEMENT *e = obj->start; e != nullptr; e = e->next) {
        if (strcmp(e->name->string, "kind") != 0
            && strcmp(e->name->string, M_CALL_KEY) != 0
            && !M_HasField(record, e->name->string)
            && !M_HasField(kind_record, e->name->string)) {
            return M_Fail(
                ctx, "%s: unknown argument %s", record->name, e->name->string);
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
        if (field->name[0] == '\0') {
            if (!M_PutScalar(ctx, buf, field->type, 0)) {
                return false;
            }
            continue;
        }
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

    const int32_t call_index = JSON_ObjectGetInt(obj, M_CALL_KEY, -1);
    if (call_index >= 0 && ctx->manifest != nullptr
        && call_index < ctx->manifest->count) {
        ctx->call = &ctx->manifest->calls[call_index];
    }

    if (record->cases == nullptr) {
        return M_CheckKeys(ctx, record, nullptr, obj)
            && M_EncodeFields(ctx, buf, record, obj);
    }

    const char *const kind = JSON_ObjectGetString(obj, "kind", nullptr);
    for (int32_t i = 0; kind != nullptr && i < record->case_count; i++) {
        const M_CASE *const c = &record->cases[i];
        if (strcmp(c->name, kind) != 0) {
            continue;
        }
        return M_CheckKeys(ctx, record, c->record, obj)
            && M_PutScalar(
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

// Rewrites the body of an anim_frames block in place from the canonical
// records to the native layout of the game: the frame layout, the frame
// count, the byte offset and rotation count of each frame, then the native
// words.
static void M_PackFrames(
    M_CTX *const ctx, M_BUF *const body, const uint32_t count)
{
    TRX_FILE *const src = File_OpenBuffer((const char *)body->data, body->size);
    VECTOR *const offsets = Vector_Create(sizeof(int32_t));
    VECTOR *const rot_counts = Vector_Create(sizeof(int32_t));
    char *native = nullptr;
    const int32_t native_size = InjectCanonical_TranscodeAnimFrames(
        src, (int32_t)count, ctx->game, &native, offsets, rot_counts);
    File_Close(src);

    M_Free(body);
    M_PutU32(body, (uint32_t)InjectCanonical_GetFrameLayout(ctx->game));
    M_PutU32(body, count);
    for (int32_t i = 0; i < (int32_t)count; i++) {
        M_PutU32(body, *(const uint32_t *)Vector_Get(offsets, i));
    }
    for (int32_t i = 0; i < (int32_t)count; i++) {
        M_PutU32(body, *(const uint32_t *)Vector_Get(rot_counts, i));
    }
    if (native_size > 0) {
        M_Put(body, native, (size_t)native_size);
    }

    Memory_FreePointer(&native);
    Vector_Free(offsets);
    Vector_Free(rot_counts);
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
                        .name = Memory_DupStr(
                            JSON_ObjectGetString(sym, "name", "")),
                    };
                }
            }
        }
    }

    if (ok && strcmp(block->name, "anim_frames") == 0) {
        M_PackFrames(ctx, &body, (uint32_t)arr->length);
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

static bool M_HasWadCommands(
    const INJECT2_WAD2_BLOCK *const blocks, const int32_t count)
{
    const INJECT2_BLOCK *const commands = M_FindBlock("anim_commands");
    for (int32_t i = 0; i < count; i++) {
        if (blocks[i].chunk_type == commands->chunk_type
            && blocks[i].block_type == commands->block_type
            && blocks[i].count != 0) {
            return true;
        }
    }
    return false;
}

static bool M_HasBlock(const JSON_ARRAY *const blocks, const char *const name)
{
    for (const JSON_ARRAY_ELEMENT *e = blocks ? blocks->start : nullptr;
         e != nullptr; e = e->next) {
        const JSON_OBJECT *const obj = JSON_ValueAsObject(e->value);
        if (obj != nullptr && obj->start != nullptr
            && strcmp(obj->start->name->string, name) == 0) {
            return true;
        }
    }
    return false;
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
    if (ok && M_HasWadCommands(wad_blocks, wad_count)
        && M_HasBlock(blocks, "anim_cmd_edits")) {
        ok = M_Fail(
            ctx,
            "the animation commands of the wad2 file and anim_command_edit"
            " cannot be in one payload; move one of them to another mod or"
            " section");
    }

    const INJECT2_BLOCK *const frames = M_FindBlock("anim_frames");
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
                    M_BUF data = {};
                    M_Put(&data, wad_blocks[i].data, wad_blocks[i].size);
                    if (wad_blocks[i].chunk_type == frames->chunk_type
                        && wad_blocks[i].block_type == frames->block_type) {
                        M_PackFrames(ctx, &data, wad_blocks[i].count);
                    }
                    M_PutU32(&body, (uint32_t)wad_blocks[i].block_type);
                    M_PutU32(&body, wad_blocks[i].count);
                    M_PutU32(&body, (uint32_t)data.size);
                    M_PutBuf(&body, &data);
                    M_Free(&data);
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
        return M_Fail(
            ctx, "the catalog of tr%d has no slot named %s", ctx->game,
            arg->text);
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

static bool M_IsFaceTypeKey(const char *const key)
{
    return strcmp(key, "face_type") == 0
        || strcmp(key, "source_face_type") == 0;
}

static bool M_RenderFaceType(
    M_CTX *const ctx, M_BUF *const buf, const char *const key,
    const MOD_VALUE *const value)
{
    for (size_t i = 0;
         value->type == MOD_VALUE_NAME && i < ARRAY_SIZE(m_FaceTypes); i++) {
        if (strcmp(value->text, m_FaceTypes[i]) == 0) {
            M_PutNumber(buf, (int64_t)i);
            return true;
        }
    }
    return M_Fail(
        ctx,
        "%s takes textured_quad, textured_triangle, coloured_quad or "
        "coloured_triangle",
        key);
}

// Writes the arguments of a call as the fields of an object, and the name of
// the call as its kind when kind is not nullptr. A call_index of 0 or more adds
// the index of the manifest call as M_CALL_KEY, which errors in the object
// name.
static bool M_RenderFields(
    M_CTX *const ctx, M_BUF *const buf, const MOD_VALUE *const call,
    const char *const kind, const int32_t call_index)
{
    bool has_kind = false;
    for (int32_t i = 0; i < call->count; i++) {
        has_kind |=
            call->keys[i] != nullptr && strcmp(call->keys[i], "kind") == 0;
    }
    M_PutText(buf, "{");
    bool first = true;
    if (call_index >= 0) {
        M_PutText(buf, M_CALL_KEY ":");
        M_PutNumber(buf, call_index);
        first = false;
    }
    if (kind != nullptr && !has_kind) {
        if (!first) {
            M_PutText(buf, ",");
        }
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
        if (M_IsFaceTypeKey(call->keys[i])) {
            if (!M_RenderFaceType(ctx, buf, call->keys[i], &call->items[i])) {
                return false;
            }
        } else if (!M_RenderValue(ctx, buf, &call->items[i], nullptr)) {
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
            ctx, buf, value, kind != nullptr ? kind : value->text, -1);
    }
    return false;
}

static int32_t M_FindKey(const MOD_VALUE *const call, const char *const key)
{
    for (int32_t i = 0; i < call->count; i++) {
        if (call->keys[i] != nullptr && strcmp(call->keys[i], key) == 0) {
            return i;
        }
    }
    return -1;
}

static MOD_VALUE M_CopyArgs(const MOD_VALUE *const call, const int32_t extra)
{
    MOD_VALUE copy = *call;
    copy.count = call->count + extra;
    copy.keys = Memory_Alloc(sizeof(char *) * (size_t)copy.count);
    copy.items = Memory_Alloc(sizeof(MOD_VALUE) * (size_t)copy.count);
    memcpy(copy.keys, call->keys, sizeof(char *) * (size_t)call->count);
    memcpy(copy.items, call->items, sizeof(MOD_VALUE) * (size_t)call->count);
    return copy;
}

static void M_FreeArgs(MOD_VALUE *const copy)
{
    Memory_Free(copy->keys);
    Memory_Free(copy->items);
}

static void M_PutRecord(M_BLOCK_TEXT *const block)
{
    if (!block->first) {
        M_PutText(&block->records, ",");
    }
    block->first = false;
}

// Writes a room add_face call with the face type that the number of vertices
// gives.
static bool M_RenderRoomAddFace(
    M_CTX *const ctx, M_BLOCK_TEXT *const block, const MOD_VALUE *const call,
    const int32_t call_index)
{
    if (M_FindKey(call, "face_type") >= 0) {
        return M_Fail(
            ctx, "add_face: the number of vertices gives the face type");
    }
    const int32_t vertices_idx = M_FindKey(call, "vertices");
    const MOD_VALUE *const vertices =
        vertices_idx >= 0 ? &call->items[vertices_idx] : nullptr;
    if (vertices == nullptr || vertices->type != MOD_VALUE_LIST
        || (vertices->count != 3 && vertices->count != 4)) {
        return M_Fail(ctx, "add_face: vertices takes 3 or 4 vertices");
    }
    MOD_VALUE face_call = M_CopyArgs(call, 1);
    face_call.keys[call->count] = "face_type";
    face_call.items[call->count] = (MOD_VALUE) {
        .type = MOD_VALUE_NAME,
        .text = (char *)(vertices->count == 4 ? "textured_quad"
                                              : "textured_triangle"),
    };
    M_PutRecord(block);
    const bool ok = M_RenderFields(
        ctx, &block->records, &face_call, "add_face", call_index);
    M_FreeArgs(&face_call);
    return ok;
}

static bool M_RenderMeshEdit(
    M_CTX *const ctx, M_BLOCK_TEXT *const block, const MOD_VALUE *const call,
    const int32_t call_index)
{
    MOD_VALUE edit = M_CopyArgs(call, ARRAY_SIZE(m_MeshEditKeys));
    edit.count = call->count;
    for (size_t i = 0; i < ARRAY_SIZE(m_MeshEditKeys); i++) {
        if (M_FindKey(call, m_MeshEditKeys[i]) < 0) {
            edit.keys[edit.count] = (char *)m_MeshEditKeys[i];
            edit.items[edit.count] = m_MeshEditDefaults[i];
            edit.count++;
        }
    }
    M_PutRecord(block);
    const bool ok =
        M_RenderFields(ctx, &block->records, &edit, nullptr, call_index);
    M_FreeArgs(&edit);
    return ok;
}

static bool M_RenderCall(
    M_CTX *const ctx, M_BLOCK_TEXT *const block, const MOD_VALUE *const call,
    const char *const kind, const int32_t call_index)
{
    if (kind == nullptr && strcmp(block->name, "mesh_edits") == 0) {
        return M_RenderMeshEdit(ctx, block, call, call_index);
    }
    if (kind != nullptr && strcmp(kind, "add_face") == 0) {
        return M_RenderRoomAddFace(ctx, block, call, call_index);
    }
    const M_FACE_LIST *face_list = nullptr;
    int32_t list_idx = -1;
    for (size_t i = 0; kind != nullptr && i < ARRAY_SIZE(m_FaceLists); i++) {
        if (strcmp(m_FaceLists[i].kind, kind) == 0) {
            face_list = &m_FaceLists[i];
            list_idx = M_FindKey(call, face_list->list);
        }
    }
    if (list_idx < 0) {
        M_PutRecord(block);
        return M_RenderFields(ctx, &block->records, call, kind, call_index);
    }

    const MOD_VALUE *const list = &call->items[list_idx];
    if (M_FindKey(call, face_list->field) >= 0) {
        return M_Fail(
            ctx, "%s: give either %s or %s", kind, face_list->field,
            face_list->list);
    }
    if (list->type != MOD_VALUE_LIST || list->count == 0) {
        return M_Fail(
            ctx, "%s: %s takes a list of one or more faces", kind,
            face_list->list);
    }
    MOD_VALUE face_call = M_CopyArgs(call, 0);
    face_call.keys[list_idx] = (char *)face_list->field;
    bool ok = true;
    for (int32_t i = 0; ok && i < list->count; i++) {
        face_call.items[list_idx] = list->items[i];
        M_PutRecord(block);
        ok = M_RenderFields(ctx, &block->records, &face_call, kind, call_index);
    }
    M_FreeArgs(&face_call);
    return ok;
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
        M_PutText(buf, "{kind:\"set_ps1_semi_transparent\",room:");
        M_PutNumber(buf, p[0] | (p[1] << 8));
        M_PutText(buf, ",face_type:");
        M_PutNumber(buf, p[2]);
        M_PutText(buf, ",face:");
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
// mod is injected, so it is written as a symbol of the file. Only the as
// argument of an append call and of a sample call can introduce such a name.
static bool M_IsMinted(const CATALOG_CONTEXT context, const MOD_ARG *const arg)
{
    if (arg == nullptr || arg->text == nullptr
        || strchr(arg->text, ':') == nullptr) {
        return false;
    }
    const CATALOG_ID id = Catalog_KeyToID(context, arg->text, NO_CATALOG_ID);
    return id == NO_CATALOG_ID || Catalog_IDToSlot(context, id, -1) < 0;
}

static const M_NAME *M_FindName(
    const M_CTX *const ctx, const int32_t context, const char *const name)
{
    for (int32_t i = 0; i < ctx->name_count; i++) {
        if (ctx->names[i].context == context
            && strcmp(ctx->names[i].name, name) == 0) {
            return &ctx->names[i];
        }
    }
    return nullptr;
}

static void M_PutSymbol(
    M_BUF *const buf, const int32_t context, const int32_t slot,
    const char *const name)
{
    char *const entry = String_Format(
        "{context:%d,slot:%d,name:\"%s\",flags:0},", context, slot, name);
    M_PutText(buf, entry);
    Memory_Free(entry);
}

// Adds a name that the payload mints to the names of the mod and to the
// symbols of the payload.
static bool M_MintName(
    M_CTX *const ctx, M_BUF *const symbols, const int32_t context,
    const int32_t slot, const char *const name)
{
    if (M_FindName(ctx, context, name) != nullptr) {
        return M_Fail(ctx, "%s is added twice", name);
    }
    if (ctx->name_count >= M_MAX_SYMBOLS) {
        return M_Fail(ctx, "too many symbols");
    }
    ctx->names[ctx->name_count++] = (M_NAME) {
        .context = context,
        .slot = slot,
        .name = Memory_DupStr(name),
        .payload = ctx->payload,
    };
    M_PutSymbol(symbols, context, slot, name);
    return true;
}

// Adds to the symbols of the payload each name of an earlier payload that
// value refers to with symbol(name). A sample name takes the next free sample
// slot of the payload.
static void M_PutSymbolRefs(
    M_CTX *const ctx, M_BUF *const symbols, int32_t *const sample_count,
    const MOD_VALUE *const value)
{
    if (value->type == MOD_VALUE_CALL && strcmp(value->text, "symbol") == 0
        && value->count == 1 && value->keys[0] == nullptr
        && (value->items[0].type == MOD_VALUE_NAME
            || value->items[0].type == MOD_VALUE_STRING)) {
        for (int32_t i = 0; i < ctx->name_count; i++) {
            M_NAME *const name = &ctx->names[i];
            if (name->payload == ctx->payload
                || strcmp(name->name, value->items[0].text) != 0) {
                continue;
            }
            name->payload = ctx->payload;
            const int32_t slot =
                name->context == 0 ? name->slot : (*sample_count)++;
            M_PutSymbol(symbols, name->context, slot, name->name);
        }
        return;
    }
    if (value->type == MOD_VALUE_CALL || value->type == MOD_VALUE_LIST) {
        for (int32_t i = 0; i < value->count; i++) {
            M_PutSymbolRefs(ctx, symbols, sample_count, &value->items[i]);
        }
    }
}

static void M_DropNames(M_CTX *const ctx, const int32_t count)
{
    while (ctx->name_count > count) {
        Memory_Free(ctx->names[--ctx->name_count].name);
    }
}

static void M_ClearSymbols(M_CTX *const ctx)
{
    for (int32_t i = 0; i < ctx->symbol_count; i++) {
        Memory_Free(ctx->symbols[i].name);
    }
    ctx->symbol_count = 0;
}

// Adds a sample to the list, or joins it to the entry before it when that one
// has the same id and values.
static bool M_AddSample(
    M_CTX *const ctx, M_SAMPLES *const list, const int32_t id,
    const int64_t params[5], const char *const file)
{
    if (list->count > 0 && id == list->last_id) {
        if (memcmp(params, list->last_params, sizeof(list->last_params)) != 0) {
            return M_Fail(ctx, "sample %d repeats with other values", id);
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

static bool M_CheckNames(
    M_CTX *const ctx, const MOD_VALUE *const record,
    const char *const *const names)
{
    for (int32_t i = 0; i < record->count; i++) {
        if (record->keys[i] == nullptr) {
            return M_Fail(ctx, "%s: an argument has no name", record->text);
        }
        bool known = false;
        for (int32_t j = 0; names[j] != nullptr; j++) {
            known |= strcmp(names[j], record->keys[i]) == 0;
        }
        if (!known) {
            return M_Fail(
                ctx, "%s: unknown argument %s", record->text, record->keys[i]);
        }
    }
    return true;
}

// Writes the records of an animation command: the 16-bit words that the
// command holds in the level, the type first, then its payload. Adds the
// number of words to word_count.
static bool M_RenderAnimCommand(
    M_CTX *const ctx, M_BUF *const buf, const char *const kind,
    const MOD_VALUE *const record, bool *const first, int32_t *const word_count)
{
    static const char *const move_names[] = { "x", "y", "z", nullptr };
    static const char *const jump_names[] = { "fall_speed", "speed", nullptr };
    static const char *const effect_names[] = {
        "frame", "effect", "fx_type", "environment", nullptr,
    };
    static const char *const no_names[] = { nullptr };
    int64_t words[4] = {};
    int32_t count = 0;
    bool is_effect = false;
    bool ok = M_CheckNames(
        ctx, record,
        strcmp(kind, "move_origin") == 0         ? move_names
            : strcmp(kind, "jump_velocity") == 0 ? jump_names
            : strcmp(kind, "attack_ready") == 0
                || strcmp(kind, "deactivate") == 0
            ? no_names
            : effect_names);
    if (!ok) {
        return false;
    }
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
        ok = M_GetInt(ctx, record, "frame", true, &words[1])
            && M_GetInt(ctx, record, "effect", true, &effect_num)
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
        if (ok && words[1] < 0) {
            ok = M_Fail(
                ctx,
                "frame: %lld is negative; the frame counts from the first"
                " frame of the animation",
                (long long)words[1]);
        }
        words[0] = strcmp(kind, "sound_fx") == 0 ? 5 : 6;
        words[2] = effect_num | (environment << 14) | fx_type;
        count = 3;
        is_effect = true;
    }
    for (int32_t i = 1; ok && i < count; i++) {
        const bool packed = i == 2 && is_effect;
        const int64_t low = packed ? 0 : INT16_MIN;
        const int64_t high = packed ? UINT16_MAX : INT16_MAX;
        if (words[i] < low || words[i] > high) {
            ok = M_Fail(
                ctx, "%s: %lld is out of range", kind, (long long)words[i]);
        }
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
    *word_count += count;
    return ok;
}

// Writes an anim_command_edit call: its commands go to anim_commands, which
// it adds to blocks when needed, and the edit gives the number of words and
// commands that it takes from there.
static bool M_RenderAnimCommandEdit(
    M_CTX *const ctx, M_BLOCK_TEXT *const edits, M_BLOCK_TEXT *const blocks,
    int32_t *const block_count, const MOD_VALUE *const record,
    const int32_t call_index)
{
    static const char *const names[] = {
        "object",
        "anim",
        "commands",
        nullptr,
    };
    static const char *const kinds[] = {
        "move_origin", "jump_velocity", "attack_ready",
        "deactivate",  "sound_fx",      "effect",
    };
    if (!M_CheckNames(ctx, record, names)) {
        return false;
    }
    const int32_t list_idx = M_FindKey(record, "commands");
    if (list_idx < 0 || record->items[list_idx].type != MOD_VALUE_LIST) {
        return M_Fail(ctx, "anim_command_edit: commands takes a list");
    }
    const MOD_VALUE *const list = &record->items[list_idx];
    M_BLOCK_TEXT *commands = nullptr;
    for (int32_t i = 0; i < *block_count; i++) {
        if (strcmp(blocks[i].name, "anim_commands") == 0) {
            commands = &blocks[i];
        }
    }
    if (commands == nullptr && list->count > 0) {
        commands = &blocks[(*block_count)++];
        *commands = (M_BLOCK_TEXT) {
            .name = Memory_DupStr("anim_commands"),
            .first = true,
        };
    }
    int32_t word_count = 0;
    for (int32_t i = 0; i < list->count; i++) {
        const MOD_VALUE *const command = &list->items[i];
        bool known = false;
        for (size_t j = 0;
             command->type == MOD_VALUE_CALL && j < ARRAY_SIZE(kinds); j++) {
            known |= strcmp(command->text, kinds[j]) == 0;
        }
        if (!known) {
            return M_Fail(
                ctx,
                "commands: expected move_origin, jump_velocity,"
                " attack_ready, deactivate, sound_fx or effect");
        }
        if (!M_RenderAnimCommand(
                ctx, &commands->records, command->text, command,
                &commands->first, &word_count)) {
            return false;
        }
    }

    MOD_VALUE edit = M_CopyArgs(record, 1);
    edit.keys[list_idx] = (char *)"raw_count";
    edit.items[list_idx] =
        (MOD_VALUE) { .type = MOD_VALUE_INT, .number = word_count };
    edit.keys[record->count] = (char *)"total_count";
    edit.items[record->count] =
        (MOD_VALUE) { .type = MOD_VALUE_INT, .number = list->count };
    M_PutRecord(edits);
    const bool ok =
        M_RenderFields(ctx, &edits->records, &edit, nullptr, call_index);
    M_FreeArgs(&edit);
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
    static const char *const names[] = {
        "object", "anim",      "mesh_count", "bounds",
        "offset", "mesh_rots", nullptr,
    };
    int64_t model_id = 0;
    int64_t anim_id = 0;
    int64_t mesh_count = 0;
    if (!M_CheckNames(ctx, record, names)
        || !M_GetInt(ctx, record, "object", true, &model_id)
        || !M_GetInt(ctx, record, "anim", true, &anim_id)
        || !M_GetInt(ctx, record, "mesh_count", false, &mesh_count)) {
        return false;
    }
    if (run->block != block || run->model_id != model_id) {
        M_FlushFrames(run);
        char *const text = String_Format(
            "%s{object:%lld,anims:[{anim:%lld,frames:[",
            block->first ? "" : ",", (long long)model_id, (long long)anim_id);
        M_PutText(&block->records, text);
        Memory_Free(text);
    } else if (run->anim_id != anim_id) {
        char *const text =
            String_Format("]},{anim:%lld,frames:[", (long long)anim_id);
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

static bool M_IsSameText(const char *const a, const char *const b)
{
    return a == b || (a != nullptr && b != nullptr && strcmp(a, b) == 0);
}

static int M_CompareText(const void *const a, const void *const b)
{
    return strcmp(*(const char *const *)a, *(const char *const *)b);
}

// Returns the lines of gates in sorted order.
static char *M_SortGates(const char *const gates)
{
    if (gates == nullptr) {
        return nullptr;
    }
    char *const copy = Memory_DupStr(gates);
    int32_t count = 1;
    for (const char *c = copy; *c != '\0'; c++) {
        count += *c == '\n' ? 1 : 0;
    }
    char **const lines = Memory_Alloc(sizeof(char *) * (size_t)count);
    lines[0] = copy;
    int32_t line = 1;
    for (char *c = copy; *c != '\0'; c++) {
        if (*c == '\n') {
            *c = '\0';
            lines[line++] = c + 1;
        }
    }
    qsort(lines, (size_t)count, sizeof(char *), M_CompareText);
    char *const sorted = Memory_Alloc(strlen(gates) + 1);
    for (int32_t i = 0; i < count; i++) {
        if (i > 0) {
            strcat(sorted, "\n");
        }
        strcat(sorted, lines[i]);
    }
    Memory_Free(lines);
    Memory_Free(copy);
    return sorted;
}

// Writes the blocks that the calls from..to of a mod.txt name. The calls become
// a JSON array of blocks, which M_EncodeChunks writes. has_content tells
// whether a chunk was written.
static bool M_IsRoomGrowth(const MOD_CALL *const call)
{
    return call->verb == MOD_VERB_RECORD && call->kind != nullptr
        && strcmp(call->block, "room_edits") == 0
        && (strcmp(call->kind, "add_vertex") == 0
            || strcmp(call->kind, "add_face") == 0
            || strcmp(call->kind, "add_sprite") == 0
            || strcmp(call->kind, "add_static3d") == 0);
}

// Writes a room_edit_meta record for each room that the calls from..to grow,
// in the order in which the rooms first grow. The record gives the number of
// vertices, faces, sprites and statics that the level loader reserves.
static void M_RenderRoomGrowth(
    const MOD_MANIFEST *const manifest, const int32_t from, const int32_t to,
    M_BLOCK_TEXT *const block)
{
    M_ROOM_GROWTH *const rooms =
        Memory_Alloc(sizeof(M_ROOM_GROWTH) * (size_t)(to - from));
    int32_t room_count = 0;
    for (int32_t i = from; i < to; i++) {
        const MOD_CALL *const call = &manifest->calls[i];
        const MOD_VALUE *const room = M_GetField(&call->record, "room");
        if (!M_IsRoomGrowth(call) || room == nullptr) {
            continue;
        }
        M_ROOM_GROWTH *growth = nullptr;
        for (int32_t j = 0; j < room_count; j++) {
            if (rooms[j].room == room->number) {
                growth = &rooms[j];
            }
        }
        if (growth == nullptr) {
            growth = &rooms[room_count++];
            growth->room = room->number;
        }
        if (strcmp(call->kind, "add_vertex") == 0) {
            growth->num_vertices++;
        } else if (strcmp(call->kind, "add_sprite") == 0) {
            growth->num_sprites++;
        } else if (strcmp(call->kind, "add_static3d") == 0) {
            growth->num_static3ds++;
        } else {
            const MOD_VALUE *const vertices =
                M_GetField(&call->record, "vertices");
            if (vertices != nullptr && vertices->count == 4) {
                growth->num_quads++;
            } else {
                growth->num_triangles++;
            }
        }
    }
    for (int32_t i = 0; i < room_count; i++) {
        const M_ROOM_GROWTH *const growth = &rooms[i];
        char *const record = String_Format(
            "%s{room:%lld,num_vertices:%d,num_quads:%d,num_triangles:%d,"
            "num_sprites:%d,num_static3ds:%d,num_sectors:0}",
            block->first ? "" : ",", (long long)growth->room,
            growth->num_vertices, growth->num_quads, growth->num_triangles,
            growth->num_sprites, growth->num_static3ds);
        M_PutText(&block->records, record);
        Memory_Free(record);
        block->first = false;
    }
    Memory_Free(rooms);
}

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
    M_BLOCK_TEXT *blocks =
        Memory_Alloc(sizeof(*blocks) * (size_t)(manifest->count + 2));
    int32_t block_count = 0;
    M_FRAME_RUN frames = {};
    bool ok = true;
    ctx->payload++;

    for (int32_t i = from; ok && i < to; i++) {
        const MOD_CALL *const call = &manifest->calls[i];
        ctx->manifest = manifest;
        ctx->call = call;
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
            if (block == nullptr && strcmp(call->block, "room_edits") == 0) {
                M_BLOCK_TEXT growth = {
                    .name = Memory_DupStr("room_edit_meta"),
                    .first = true,
                };
                M_RenderRoomGrowth(manifest, from, to, &growth);
                if (growth.first) {
                    Memory_Free(growth.name);
                } else {
                    blocks[block_count++] = growth;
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
            M_PutSymbolRefs(ctx, &symbols, &symbol_sample_count, record);
            if (strcmp(call->block, "anim_cmd_edits") == 0) {
                ok = M_RenderAnimCommandEdit(
                    ctx, block, blocks, &block_count, record, i);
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
                ok = M_RenderCall(ctx, block, record, call->kind, i);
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
            if (minted && call->verb != MOD_VERB_APPEND) {
                ok = M_Fail(
                    ctx, "no object is named %s; only append can add a name",
                    as->text);
            } else if (minted) {
                ok = M_MintName(ctx, &symbols, 0, slot, as->text);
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
                    ok = M_Fail(ctx, "unknown kind %s", type->text);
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
            const MOD_ARG *const as = Mod_Call_Get(call, "as");
            const MOD_ARG *const name =
                as != nullptr ? as : Mod_Call_Get(call, "id");
            const bool minted =
                name != nullptr && M_IsMinted(CATALOG_SAMPLES, name);
            int32_t id = 0;
            if (name == nullptr
                || (as != nullptr && Mod_Call_Get(call, "id") != nullptr)) {
                ok = M_Fail(ctx, "give either id or as to a sample");
            } else if (minted && as != nullptr) {
                id = symbol_sample_count++;
                last_symbol = name->text;
                ok = M_MintName(ctx, &symbols, 2, id, name->text);
            } else if (minted) {
                if (last_symbol != nullptr
                    && strcmp(last_symbol, name->text) == 0) {
                    id = named_samples.last_id;
                } else if (M_FindName(ctx, 2, name->text) != nullptr) {
                    ok = M_Fail(
                        ctx, "the samples of %s do not follow each other",
                        name->text);
                } else {
                    ok = M_Fail(
                        ctx, "no sample is named %s; only as can add a name",
                        name->text);
                }
            } else {
                ok = M_ResolveSlot(ctx, name, CATALOG_SAMPLES, &id);
            }
            if (ok && (strpbrk(file, "\\\"") != nullptr)) {
                ok = M_Fail(ctx, "bad file name");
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
                    ctx, minted ? &named_samples : &samples, id, params, file);
            }
        }
    }
    if (ok && wad_file != nullptr && strpbrk(wad_file, "\\\"") != nullptr) {
        ok = M_Fail(ctx, "bad file name");
    }
    ctx->call = nullptr;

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
        ctx->manifest = nullptr;
        ctx->call = nullptr;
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
    M_ClearSymbols(ctx);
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

// Returns whether a call adds data to a payload.
static bool M_HasContent(const MOD_CALL *const call)
{
    switch (call->verb) {
    case MOD_VERB_INSERT:
    case MOD_VERB_APPEND:
    case MOD_VERB_STATIC:
    case MOD_VERB_SPRITE_SEQUENCE:
    case MOD_VERB_SAMPLE:
    case MOD_VERB_RECORD:
        return true;
    default:
        return false;
    }
}

// Fails when a call grows a room that the calls from..before of an earlier
// run grow. Each run makes its own payload, so the indices of the vertices
// and faces of the later run would depend on the gates of the earlier one.
static bool M_CheckGrowthRun(
    M_CTX *const ctx, const MOD_MANIFEST *const manifest, const int32_t from,
    const int32_t before, const int32_t index)
{
    const MOD_CALL *const call = &manifest->calls[index];
    const MOD_VALUE *const room =
        M_IsRoomGrowth(call) ? M_GetField(&call->record, "room") : nullptr;
    for (int32_t i = from; room != nullptr && i <= before; i++) {
        const MOD_CALL *const other = &manifest->calls[i];
        const MOD_VALUE *const other_room = M_IsRoomGrowth(other)
            ? M_GetField(&other->record, "room")
            : nullptr;
        if (other_room != nullptr && other_room->number == room->number) {
            ctx->call = call;
            M_Fail(
                ctx, "room %lld grows under other when= and unless= at %s:%d",
                (long long)room->number, other->file, other->line);
            ctx->call = nullptr;
            return false;
        }
    }
    return true;
}

// Compiles the calls from..to of a section into one payload for each run of
// calls with the same gates, so that the payloads keep the order of the calls.
// The when of a payload is the mod gates in when, followed by the call gates.
// Each payload starts with prefix.
static bool M_CompileSection(
    M_CTX *const ctx, M_PAYLOADS *const payloads,
    const MOD_MANIFEST *const manifest, const M_GATES *const call_gates,
    const M_BUF *const prefix, const int32_t from, const int32_t to,
    const char *const level, const char *const requires, const char *const when)
{
    bool ok = true;
    int32_t start = from;
    while (ok && start < to) {
        if (!M_HasContent(&manifest->calls[start])) {
            start++;
            continue;
        }
        const M_GATES *const gates = &call_gates[start];
        int32_t end = start + 1;
        while (end < to
               && (!M_HasContent(&manifest->calls[end])
                   || M_IsSameText(call_gates[end].key, gates->key))) {
            end++;
        }
        for (int32_t i = start; ok && i < end; i++) {
            ok = M_CheckGrowthRun(ctx, manifest, from, start - 1, i);
        }
        if (!ok) {
            break;
        }
        M_BUF buf = {};
        M_PutBuf(&buf, prefix);
        bool has_content = false;
        ok = M_EncodeManifest(ctx, &buf, manifest, start, end, &has_content);
        if (ok && has_content) {
            char *const joined = gates->text == nullptr ? nullptr
                : when == nullptr ? Memory_DupStr(gates->text)
                                  : String_Format("%s\n%s", when, gates->text);
            M_AddPayload(
                payloads, M_FindFileType("general"), &buf, level, requires,
                joined != nullptr ? joined : when);
            Memory_Free(joined);
        }
        M_Free(&buf);
        start = end;
    }
    return ok;
}

// Compiles the mod.txt of the mod. The calls before the first level header make
// one payload that always applies. Each run of level headers, with the calls
// that follow it, makes one payload for each level file that the headers name,
// which applies when the structure hash of the level is one of theirs.
// Calls with when= or unless= split a section into further payloads. The
// names that the calls before the first level header mint are known in every
// level; those of a level section only in that level.
static bool M_CompileManifest(
    M_CTX *const ctx, M_PAYLOADS *const payloads, const char *const path)
{
    char *text = nullptr;
    size_t size = 0;
    if (!M_LoadFile(ctx, "mod.txt", &text, &size)) {
        return M_Fail(ctx, "cannot read mod.txt");
    }
    char *const terminated = Memory_Alloc(size + 1);
    memcpy(terminated, text, size);
    Memory_FreePointer(&text);

    MOD_MANIFEST manifest = {};
    char *const label = String_Format("%s/mod.txt", ctx->id);
    const RESULT parsed = Mod_Manifest_ParseWithIncludes(
        terminated, label, M_ReadInclude, ctx, ctx->game, &manifest);
    bool ok = IS_OK(parsed);
    if (!ok) {
        M_Fail(ctx, "%s", parsed.msg);
        IGNORE(parsed);
    }
    Memory_Free(terminated);
    Memory_Free(label);

    char *requires = nullptr;
    char *const when = ok ? Mod_Manifest_GetGates(&manifest) : nullptr;
    M_GATES *const call_gates = Memory_Alloc(
        sizeof(M_GATES) * (size_t)(manifest.count > 0 ? manifest.count : 1));
    for (int32_t k = 0; k < manifest.count; k++) {
        call_gates[k].text = Mod_Call_GetGates(&manifest.calls[k], nullptr);
        call_gates[k].key = M_SortGates(call_gates[k].text);
    }
    for (int32_t k = 0; ok && k < manifest.count; k++) {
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

    const bool is_mod_disabled =
        Mod_Manifest_FindDisabled(
            &manifest, 0, Mod_Manifest_GetFirstLevel(&manifest))
        != nullptr;
    int32_t global_name_count = 0;
    int32_t i = 0;
    while (ok && !is_mod_disabled && i <= manifest.count) {
        int32_t header_end = i;
        while (header_end < manifest.count
               && manifest.calls[header_end].verb == MOD_VERB_LEVEL) {
            header_end++;
        }
        const int32_t end = Mod_Manifest_GetSectionEnd(&manifest, i);

        const bool is_disabled = i < manifest.count
            && Mod_Manifest_FindDisabled(&manifest, i, end) != nullptr;
        if (ok && header_end == i && !is_disabled) {
            // Content before any header applies to every level.
            M_BUF buf = {};
            M_PutU32(&buf, 0);
            ok = M_CompileSection(
                ctx, payloads, &manifest, call_gates, &buf, i, end, nullptr,
                requires, when);
            M_Free(&buf);
            global_name_count = ctx->name_count;
        }

        for (int32_t h = i; ok && !is_disabled && h < header_end; h++) {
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
                M_DropNames(ctx, global_name_count);
                ok = M_CompileSection(
                    ctx, payloads, &manifest, call_gates, &buf, header_end, end,
                    file, requires, when);
            }
            M_Free(&buf);
        }
        if (end == i) {
            break;
        }
        i = end;
    }
    for (int32_t k = 0; k < manifest.count; k++) {
        Memory_Free(call_gates[k].text);
        Memory_Free(call_gates[k].key);
    }
    Memory_Free(call_gates);
    Mod_Manifest_Free(&manifest);
    Memory_Free(requires);
    Memory_Free(when);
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
    const char *const path, const int32_t game, INJECT2_PAYLOAD **const out,
    int32_t *const count, char **const error)
{
    return Inject2_CompileWithInputs(path, game, out, count, error, nullptr);
}

RESULT Inject2_CompileWithInputs(
    const char *const path, const int32_t game, INJECT2_PAYLOAD **const out,
    int32_t *const count, char **const error, char **const inputs)
{
    *out = nullptr;
    *count = 0;
    M_INPUTS listed = {};
    M_CTX *const ctx = Memory_Alloc(sizeof(M_CTX));
    ctx->dir = path;
    ctx->game = game;
    ctx->inputs = inputs != nullptr ? &listed : nullptr;
    const char *const base = strrchr(path, '/');
    const size_t base_len = strlen(base != nullptr ? base + 1 : path);
    ctx->id = Memory_DupStr(base != nullptr ? base + 1 : path);
    if (base_len > 4 && strcmp(ctx->id + base_len - 4, ".zip") == 0) {
        ctx->id[base_len - 4] = '\0';
    }

    M_PAYLOADS payloads = {};
    bool ok = true;

    const size_t path_len = strlen(path);
    if (path_len > 4 && strcmp(path + path_len - 4, ".zip") == 0) {
        M_AddInput(ctx, path);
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

    M_DropNames(ctx, 0);
    M_ClearSymbols(ctx);
    Memory_FreePointer(&ctx->error);
    Memory_Free(ctx->id);
    Zip_Close(ctx->zip);
    Memory_Free(ctx);
    if (inputs != nullptr) {
        M_Put(&listed.text, "", 1);
        *inputs = (char *)listed.text.data;
    }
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
