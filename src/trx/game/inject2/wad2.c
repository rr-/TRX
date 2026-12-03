#include <trx/game/inject2/wad2.h>

#include <trx/core/memory.h>

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M_TEX_SIZE 256

typedef struct M_ALLOC {
    struct M_ALLOC *next;
} M_ALLOC;

typedef struct {
    uint8_t *data;
    size_t size;
} M_BLOB;

typedef struct {
    const uint8_t *p;
    const uint8_t *end;
    bool failed;
} M_CUR;

typedef struct {
    char id[64];
    M_CUR body;
} M_CHUNK;

typedef struct {
    int32_t state_id;
    int32_t disp_count;
    int32_t disp_first;
} M_CHANGE;

typedef struct {
    int32_t in;
    int32_t out;
    int32_t next_anim;
    int32_t next_frame;
} M_DISP;

typedef struct {
    int32_t index;
    int32_t owner_first;
    int32_t frame_offset;
    int32_t frame_start;
    int32_t frame_size;
    int32_t state_change_offset;
    int32_t anim_command;
    int32_t accel;
    int32_t lat_accel;
    int32_t state_id;
    int32_t end_frame;
    int32_t frame_rate;
    int32_t next_rel;
    int32_t next_frame_rel;
    int32_t speed;
    int32_t lat_speed;
    M_BLOB *frames;
    int32_t frame_count;
    int32_t frame_cap;
    M_CHANGE *changes;
    int32_t change_count;
    int32_t change_cap;
    M_DISP *disps;
    int32_t disp_count;
    int32_t disp_cap;
    int16_t *words;
    int32_t word_count;
    int32_t word_cap;
    int32_t command_count;
} M_ANIM;

typedef struct {
    uint32_t flags;
    int32_t x;
    int32_t y;
    int32_t z;
    bool present;
} M_BONE;

typedef struct {
    int32_t kind;
    int32_t id;
    uint16_t num_meshes;
    uint16_t start_mesh;
    uint32_t mesh_tree;
    uint32_t frame_offset;
    uint16_t animation;
    M_BLOB *meshes;
    int32_t mesh_count;
    int32_t mesh_cap;
    M_BONE *bones;
    int32_t bone_count;
    int32_t bone_cap;
} M_MOVEABLE;

typedef struct {
    uint32_t id;
    uint16_t mesh;
    int16_t vis[6];
    int16_t col[6];
    uint16_t flags;
    M_BLOB mesh_blob;
} M_STATIC;

typedef struct {
    int32_t key;
    const uint8_t *rgba;
} M_PAGE;

typedef struct {
    int32_t key;
    int32_t width;
    int32_t height;
    const uint8_t *bgra;
    int32_t sides[4];
    int32_t page;
    int32_t x;
    int32_t y;
    bool placed;
} M_SPRITE_IMAGE;

typedef struct {
    int32_t id;
    int32_t kind;
    int32_t *images;
    int32_t count;
    int32_t cap;
} M_SPRITE_SEQUENCE;

typedef struct {
    int32_t page;
    int32_t x0;
    int32_t y0;
    int32_t x1;
    int32_t y1;
    int32_t out_page;
    int32_t out_x;
    int32_t out_y;
} M_AREA;

typedef struct {
    uint8_t data[38];
    bool animated;
} M_OBJTEX;

typedef struct {
    int32_t page_key;
    float uv[4][2];
    int32_t repeat;
} M_ANIM_FRAME;

typedef struct {
    M_ANIM_FRAME *frames;
    int32_t frame_count;
    int32_t frame_cap;
} M_ANIM_SET;

typedef struct {
    int32_t set;
    int32_t variation;
    bool reversed;
    int32_t blend;
    int32_t first;
    int32_t count;
} M_ANIM_RANGE;

typedef struct {
    M_BLOB blob;
    uint32_t offset;
} M_SEEN_MESH;

typedef struct {
    int32_t idx[4];
    int32_t shine;
    int32_t page_key;
    float uv[4][2];
    int32_t blend;
    bool quad;
    bool double_sided;
} M_POLY;

typedef struct {
    uint32_t offset;
    M_BLOB blob;
} M_PLACED_MESH;

typedef struct {
    M_ALLOC *allocs;
    char *error;

    M_PAGE *pages;
    int32_t page_count;
    int32_t page_cap;

    const uint8_t **sprites;
    int32_t sprite_count;
    int32_t sprite_cap;

    const uint8_t **seqs;
    int32_t seq_count;
    int32_t seq_cap;

    M_SPRITE_IMAGE *images;
    int32_t image_count;
    int32_t image_cap;
    M_SPRITE_SEQUENCE *sequences;
    int32_t sequence_count;
    int32_t sequence_cap;
    bool sprites_started;
    bool after_tr3;

    M_MOVEABLE *moveables;
    int32_t moveable_count;
    int32_t moveable_cap;

    M_STATIC *statics;
    int32_t static_count;
    int32_t static_cap;

    M_ANIM *anims;
    int32_t anim_count;
    int32_t anim_cap;

    const uint8_t *ptrs;
    size_t ptrs_size;
    const uint8_t *objtex;
    size_t objtex_size;

    const INJECT2_WAD2_SLOT *slots;
    int32_t slot_count;
    M_AREA *areas;
    int32_t area_count;
    int32_t area_cap;
    M_OBJTEX *objtexes;
    int32_t objtex_count;
    int32_t objtex_cap;
    M_ANIM_SET *sets;
    int32_t set_count;
    int32_t set_cap;
    M_ANIM_RANGE *ranges;
    int32_t range_count;
    int32_t range_cap;
    uint8_t **out_pages;
    int32_t out_page_count;
    int32_t out_page_cap;
    int32_t shelf_x;
    int32_t shelf_y;
    int32_t shelf_h;
    uint8_t *out_indexed;
    uint8_t palette[256][3];
    M_SEEN_MESH *seen;
    int32_t seen_count;
    int32_t seen_cap;
    uint32_t mesh_bytes;
    uint32_t *ptr_list;
    int32_t ptr_count;
    int32_t ptr_cap;
    int32_t frames_total;
    int32_t changes_total;
    int32_t words_total;
    int32_t bones_total;
    int32_t frame_base;
} M_CTX;

typedef struct {
    uint8_t *data;
    size_t size;
    size_t cap;
} M_BUF;

// Corners of an animated texture frame that a polygon can use: the quad
// itself, or one of the four triangles that Tomb Editor's compiler cuts from
// it.
static const int32_t m_FrameCorners[5][4] = {
    { 0, 1, 2, 3 },  { 0, 1, 2, -1 }, { 0, 2, 3, -1 },
    { 0, 1, 3, -1 }, { 1, 2, 3, -1 },
};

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

static void *M_Alloc(M_CTX *const ctx, const size_t size)
{
    M_ALLOC *const a = Memory_Alloc(sizeof(M_ALLOC) + size);
    a->next = ctx->allocs;
    ctx->allocs = a;
    return a + 1;
}

static void *M_Grow(
    M_CTX *const ctx, void *const old, const int32_t count, int32_t *const cap,
    const size_t elem)
{
    if (count < *cap) {
        return old;
    }
    const int32_t new_cap = *cap == 0 ? 8 : *cap * 2;
    void *const grown = M_Alloc(ctx, (size_t)new_cap * elem);
    if (*cap > 0) {
        memcpy(grown, old, (size_t)*cap * elem);
    }
    *cap = new_cap;
    return grown;
}

static void M_BufPut(
    M_CTX *const ctx, M_BUF *const buf, const void *const data,
    const size_t size)
{
    if (buf->size + size > buf->cap) {
        size_t cap = buf->cap == 0 ? 256 : buf->cap;
        while (cap < buf->size + size) {
            cap *= 2;
        }
        uint8_t *const grown = M_Alloc(ctx, cap);
        if (buf->size > 0) {
            memcpy(grown, buf->data, buf->size);
        }
        buf->data = grown;
        buf->cap = cap;
    }
    if (size > 0) {
        memcpy(buf->data + buf->size, data, size);
    }
    buf->size += size;
}

static void M_BufU16(M_CTX *const ctx, M_BUF *const buf, const uint16_t v)
{
    M_BufPut(ctx, buf, &v, 2);
}

static void M_BufU32(M_CTX *const ctx, M_BUF *const buf, const uint32_t v)
{
    M_BufPut(ctx, buf, &v, 4);
}

static int64_t M_Leb(M_CUR *const c)
{
    uint64_t result = 0;
    int32_t shift = 0;
    uint8_t byte = 0;
    do {
        if (c->p >= c->end || shift > 63) {
            c->failed = true;
            return 0;
        }
        byte = *c->p++;
        result |= (uint64_t)(byte & 0x7F) << shift;
        shift += 7;
    } while ((byte & 0x80) != 0);
    if (shift < 64 && (byte & 0x40) != 0) {
        result |= ~(uint64_t)0 << shift;
    }
    return (int64_t)result;
}

static float M_Float(M_CUR *const c)
{
    float v = 0.0f;
    if (c->end - c->p < 4) {
        c->failed = true;
        return v;
    }
    memcpy(&v, c->p, 4);
    c->p += 4;
    return v;
}

static int32_t M_Int32(M_CUR *const c)
{
    int32_t v = 0;
    if (c->end - c->p < 4) {
        c->failed = true;
        return v;
    }
    memcpy(&v, c->p, 4);
    c->p += 4;
    return v;
}

static bool M_NextChunk(M_CUR *const c, M_CHUNK *const chunk)
{
    if (c->failed || c->p >= c->end) {
        return false;
    }
    const int64_t id_len = M_Leb(c);
    if (c->failed || id_len == 0) {
        return false;
    }
    if (id_len < 0 || id_len >= (int64_t)sizeof(chunk->id)
        || c->end - c->p < id_len) {
        c->failed = true;
        return false;
    }
    memcpy(chunk->id, c->p, (size_t)id_len);
    chunk->id[id_len] = '\0';
    c->p += id_len;
    const int64_t size = M_Leb(c);
    if (c->failed || size < 0 || c->end - c->p < size) {
        c->failed = true;
        return false;
    }
    chunk->body = (M_CUR) { .p = c->p, .end = c->p + size };
    c->p += size;
    return true;
}

static bool M_Is(const M_CHUNK *const chunk, const char *const id)
{
    return strcmp(chunk->id, id) == 0;
}

static void M_Vec3(M_CUR *const c, float v[3])
{
    v[0] = M_Float(c);
    v[1] = M_Float(c);
    v[2] = M_Float(c);
}

static int64_t M_Round(const double v)
{
    return (int64_t)(v < 0.0 ? v - 0.5 : v + 0.5);
}

static int32_t M_CommandParams(const int32_t type)
{
    switch (type) {
    case 1:
        return 3;
    case 2:
    case 5:
    case 6:
        return 2;
    case 3:
    case 4:
        return 0;
    default:
        return -1;
    }
}

static int M_ComparePlaced(const void *const a, const void *const b)
{
    const uint32_t x = ((const M_PLACED_MESH *)a)->offset;
    const uint32_t y = ((const M_PLACED_MESH *)b)->offset;
    return x < y ? -1 : x > y ? 1 : 0;
}

static bool M_BuildMeshes(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    const int32_t ptr_count = (int32_t)(ctx->ptrs_size / 4);
    uint32_t *const ptrs = M_Alloc(ctx, ctx->ptrs_size + 4);
    if (ctx->ptrs_size > 0) {
        memcpy(ptrs, ctx->ptrs, ctx->ptrs_size);
    }
    M_PLACED_MESH *placed = nullptr;
    int32_t placed_count = 0;
    int32_t placed_cap = 0;

    for (int32_t pass = 0; pass < 2; pass++) {
        const int32_t n = pass == 0 ? ctx->moveable_count : ctx->static_count;
        for (int32_t i = 0; i < n; i++) {
            const int32_t meshes = pass == 0 ? ctx->moveables[i].mesh_count : 1;
            for (int32_t j = 0; j < meshes; j++) {
                int32_t slot;
                M_BLOB blob;
                if (pass == 0) {
                    const M_MOVEABLE *const mv = &ctx->moveables[i];
                    slot = mv->start_mesh + j;
                    blob = mv->meshes[j];
                } else {
                    slot = ctx->statics[i].mesh;
                    blob = ctx->statics[i].mesh_blob;
                }
                if (slot < 0 || slot >= ptr_count) {
                    return M_Fail(
                        ctx, "mesh slot %d is outside the pointers", slot);
                }
                bool found = false;
                for (int32_t k = 0; k < placed_count; k++) {
                    if (placed[k].offset == ptrs[slot]) {
                        found = true;
                        if (placed[k].blob.size != blob.size
                            || memcmp(placed[k].blob.data, blob.data, blob.size)
                                != 0) {
                            return M_Fail(
                                ctx, "two meshes share the pointer %u",
                                ptrs[slot]);
                        }
                    }
                }
                if (!found) {
                    placed = M_Grow(
                        ctx, placed, placed_count, &placed_cap,
                        sizeof(*placed));
                    placed[placed_count++] =
                        (M_PLACED_MESH) { .offset = ptrs[slot], .blob = blob };
                }
            }
        }
    }

    qsort(placed, (size_t)placed_count, sizeof(*placed), M_ComparePlaced);
    uint32_t at = 0;
    for (int32_t i = 0; i < placed_count; i++) {
        if (placed[i].offset != at) {
            return M_Fail(ctx, "the meshes leave a gap at %u", at);
        }
        M_BufPut(ctx, out, placed[i].blob.data, placed[i].blob.size);
        at += (uint32_t)placed[i].blob.size;
    }
    *count = (uint32_t)placed_count;
    return true;
}

static M_ANIM *M_FindAnim(M_CTX *const ctx, const int32_t index)
{
    return index >= 0 && index < ctx->anim_count ? &ctx->anims[index] : nullptr;
}

static bool M_SortAnims(M_CTX *const ctx)
{
    M_ANIM *const sorted =
        M_Alloc(ctx, sizeof(M_ANIM) * (size_t)(ctx->anim_count + 1));
    bool *const seen = M_Alloc(ctx, (size_t)ctx->anim_count + 1);
    for (int32_t i = 0; i < ctx->anim_count; i++) {
        const int32_t index = ctx->anims[i].index;
        if (index < 0 || index >= ctx->anim_count || seen[index]) {
            return M_Fail(ctx, "the animation indices have a gap or repeat");
        }
        seen[index] = true;
        sorted[index] = ctx->anims[i];
    }
    ctx->anims = sorted;
    return true;
}

static bool M_BuildAnims(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    for (int32_t i = 0; i < ctx->anim_count; i++) {
        const M_ANIM *const a = &ctx->anims[i];
        const int32_t next = a->owner_first + a->next_rel;
        const M_ANIM *const target = M_FindAnim(ctx, next);
        if (target == nullptr) {
            return M_Fail(ctx, "animation %d jumps outside the file", i);
        }
        M_BufU32(ctx, out, (uint32_t)a->frame_offset);
        const uint8_t bytes[2] = { (uint8_t)a->frame_rate,
                                   (uint8_t)a->frame_size };
        M_BufPut(ctx, out, bytes, 2);
        M_BufU16(ctx, out, (uint16_t)a->state_id);
        M_BufU32(ctx, out, (uint32_t)a->speed);
        M_BufU32(ctx, out, (uint32_t)a->accel);
        M_BufU32(ctx, out, (uint32_t)a->lat_speed);
        M_BufU32(ctx, out, (uint32_t)a->lat_accel);
        M_BufU16(ctx, out, (uint16_t)a->frame_start);
        M_BufU16(ctx, out, (uint16_t)(a->frame_start + a->end_frame));
        M_BufU16(ctx, out, (uint16_t)next);
        M_BufU16(ctx, out, (uint16_t)(target->frame_start + a->next_frame_rel));
        M_BufU16(ctx, out, (uint16_t)a->change_count);
        M_BufU16(ctx, out, (uint16_t)a->state_change_offset);
        M_BufU16(ctx, out, (uint16_t)a->command_count);
        M_BufU16(ctx, out, (uint16_t)a->anim_command);
    }
    *count = (uint32_t)ctx->anim_count;
    return true;
}

static bool M_BuildChanges(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    uint32_t total = 0;
    uint32_t dispatches = 0;
    for (int32_t i = 0; i < ctx->anim_count; i++) {
        const M_ANIM *const a = &ctx->anims[i];
        for (int32_t j = 0; j < a->change_count; j++) {
            M_BufU16(ctx, out, (uint16_t)a->changes[j].state_id);
            M_BufU16(ctx, out, (uint16_t)a->changes[j].disp_count);
            M_BufU16(ctx, out, (uint16_t)dispatches);
            dispatches += (uint32_t)a->changes[j].disp_count;
            total++;
        }
    }
    *count = total;
    return true;
}

static bool M_BuildRanges(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    uint32_t total = 0;
    for (int32_t i = 0; i < ctx->anim_count; i++) {
        const M_ANIM *const a = &ctx->anims[i];
        for (int32_t j = 0; j < a->disp_count; j++) {
            const M_DISP *const d = &a->disps[j];
            const int32_t next = a->owner_first + d->next_anim;
            const M_ANIM *const target = M_FindAnim(ctx, next);
            if (target == nullptr) {
                return M_Fail(ctx, "a dispatch jumps outside the file");
            }
            M_BufU16(ctx, out, (uint16_t)(a->frame_start + d->in));
            M_BufU16(ctx, out, (uint16_t)(a->frame_start + d->out));
            M_BufU16(ctx, out, (uint16_t)next);
            M_BufU16(ctx, out, (uint16_t)(target->frame_start + d->next_frame));
            total++;
        }
    }
    *count = total;
    return true;
}

static bool M_BuildCommands(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    uint32_t total = 0;
    for (int32_t i = 0; i < ctx->anim_count; i++) {
        M_BufPut(
            ctx, out, ctx->anims[i].words,
            (size_t)ctx->anims[i].word_count * 2);
        total += (uint32_t)ctx->anims[i].word_count;
    }
    *count = total;
    return true;
}

static bool M_BuildBones(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    M_BONE *table = nullptr;
    int32_t table_count = 0;
    int32_t table_cap = 0;
    for (int32_t i = 0; i < ctx->moveable_count; i++) {
        const M_MOVEABLE *const mv = &ctx->moveables[i];
        for (int32_t j = 1; j < mv->bone_count; j++) {
            const int32_t at = (int32_t)(mv->mesh_tree / 4) + j - 1;
            while (table_count <= at) {
                table =
                    M_Grow(ctx, table, table_count, &table_cap, sizeof(*table));
                table[table_count++] = (M_BONE) {};
            }
            if (table[at].present
                && (table[at].flags != mv->bones[j].flags
                    || table[at].x != mv->bones[j].x
                    || table[at].y != mv->bones[j].y
                    || table[at].z != mv->bones[j].z)) {
                return M_Fail(ctx, "two models disagree on bone %d", at);
            }
            table[at] = mv->bones[j];
        }
    }
    for (int32_t i = 0; i < table_count; i++) {
        if (!table[i].present) {
            return M_Fail(ctx, "bone %d is missing", i);
        }
        M_BufU32(ctx, out, table[i].flags);
        M_BufU32(ctx, out, (uint32_t)table[i].x);
        M_BufU32(ctx, out, (uint32_t)table[i].y);
        M_BufU32(ctx, out, (uint32_t)table[i].z);
    }
    *count = (uint32_t)table_count;
    return true;
}

static bool M_BuildFrames(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    M_BLOB *table = nullptr;
    int32_t table_count = 0;
    int32_t table_cap = 0;
    for (int32_t i = 0; i < ctx->anim_count; i++) {
        const M_ANIM *const a = &ctx->anims[i];
        for (int32_t j = 0; j < a->frame_count; j++) {
            const int32_t at = a->frame_offset + j;
            while (table_count <= at) {
                table =
                    M_Grow(ctx, table, table_count, &table_cap, sizeof(*table));
                table[table_count++] = (M_BLOB) {};
            }
            if (table[at].data != nullptr
                && (table[at].size != a->frames[j].size
                    || memcmp(
                           table[at].data, a->frames[j].data, a->frames[j].size)
                        != 0)) {
                return M_Fail(ctx, "two animations disagree on frame %d", at);
            }
            table[at] = a->frames[j];
        }
    }
    for (int32_t i = 0; i < table_count; i++) {
        if (table[i].data == nullptr) {
            return M_Fail(ctx, "frame %d is missing", i);
        }
        M_BufPut(ctx, out, table[i].data, table[i].size);
    }
    *count = (uint32_t)table_count;
    return true;
}

static bool M_BuildObjects(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    uint32_t total = 0;
    for (int32_t i = 0; i < ctx->moveable_count; i++) {
        const M_MOVEABLE *const mv = &ctx->moveables[i];
        M_BufU32(ctx, out, (uint32_t)mv->kind);
        M_BufU32(ctx, out, (uint32_t)mv->id);
        M_BufU16(ctx, out, mv->num_meshes);
        M_BufU16(ctx, out, mv->start_mesh);
        M_BufU32(ctx, out, mv->mesh_tree);
        M_BufU32(ctx, out, mv->frame_offset);
        M_BufU16(ctx, out, mv->animation);
        total++;
    }
    *count = total;
    return true;
}

static bool M_BuildStatics(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    for (int32_t i = 0; i < ctx->static_count; i++) {
        const M_STATIC *const s = &ctx->statics[i];
        M_BufU32(ctx, out, s->id);
        M_BufU16(ctx, out, s->mesh);
        M_BufPut(ctx, out, s->vis, sizeof(s->vis));
        M_BufPut(ctx, out, s->col, sizeof(s->col));
        M_BufU16(ctx, out, s->flags);
    }
    *count = (uint32_t)ctx->static_count;
    return true;
}

// Reading of a .wad2 file as Tomb Editor saves it. The numbers a level needs
// but a .wad2 file does not hold are derived the way Tomb Editor's compiler
// derives them: textures are packed into pages, polygons name the object
// textures, and animation tables get running offsets.

static int16_t M_Trunc16(const float v)
{
    const float c = v < -32768.0f ? -32768.0f : v > 32767.0f ? 32767.0f : v;
    return (int16_t)(int32_t)c;
}

static int16_t M_Round16(const float v)
{
    const float c = v < -32768.0f ? -32768.0f : v > 32767.0f ? 32767.0f : v;
    return (int16_t)(int32_t)nearbyintf(c);
}

static int16_t M_Angle10(const float degrees, const bool mirror)
{
    const double angle = (mirror ? -degrees : degrees) * (65536.0 / 360.0);
    return (int16_t)((((int32_t)nearbyint(angle) >> 6) & 0x3FF) << 6);
}

static const M_PAGE *M_FindPage(const M_CTX *const ctx, const int32_t key)
{
    for (int32_t i = 0; i < ctx->page_count; i++) {
        if (ctx->pages[i].key == key) {
            return &ctx->pages[i];
        }
    }
    return nullptr;
}

static bool M_Reserve(
    M_CTX *const ctx, const int32_t w, const int32_t h, int32_t *const page,
    int32_t *const x, int32_t *const y)
{
    if (w > M_TEX_SIZE || h > M_TEX_SIZE) {
        return M_Fail(ctx, "a texture area is larger than a page");
    }
    if (ctx->out_page_count > 0 && ctx->shelf_x + w > M_TEX_SIZE) {
        ctx->shelf_x = 0;
        ctx->shelf_y += ctx->shelf_h;
        ctx->shelf_h = 0;
    }
    if (ctx->out_page_count == 0 || ctx->shelf_y + h > M_TEX_SIZE) {
        ctx->out_pages = M_Grow(
            ctx, ctx->out_pages, ctx->out_page_count, &ctx->out_page_cap,
            sizeof(*ctx->out_pages));
        ctx->out_pages[ctx->out_page_count++] =
            M_Alloc(ctx, M_TEX_SIZE * M_TEX_SIZE * 4);
        ctx->shelf_x = 0;
        ctx->shelf_y = 0;
        ctx->shelf_h = 0;
    }
    *page = ctx->out_page_count - 1;
    *x = ctx->shelf_x;
    *y = ctx->shelf_y;
    ctx->shelf_x += w;
    ctx->shelf_h = h > ctx->shelf_h ? h : ctx->shelf_h;
    return true;
}

static bool M_PlaceArea(M_CTX *const ctx, M_AREA *const area)
{
    const int32_t w = area->x1 - area->x0 + 1;
    const int32_t h = area->y1 - area->y0 + 1;
    if (!M_Reserve(ctx, w, h, &area->out_page, &area->out_x, &area->out_y)) {
        return false;
    }

    const M_PAGE *const src = M_FindPage(ctx, area->page);
    uint8_t *const dst = ctx->out_pages[area->out_page];
    for (int32_t y = 0; y < h - 1; y++) {
        for (int32_t x = 0; x < w - 1; x++) {
            const uint8_t *const in =
                src->rgba + ((area->y0 + y) * M_TEX_SIZE + area->x0 + x) * 4;
            uint8_t *const out =
                dst + ((area->out_y + y) * M_TEX_SIZE + area->out_x + x) * 4;
            out[0] = in[2];
            out[1] = in[1];
            out[2] = in[0];
            out[3] = in[3];
        }
    }
    return true;
}

// Pulls the coordinates half a pixel towards their centre, which is what
// Tomb Editor does for textures that it packs without padding.
static void M_CorrectCoords(float uv[4][2], const int32_t count)
{
    // Centroid of the polygon outline, which differs from the mean of the
    // corners for a quad that is not a parallelogram.
    float area = 0.0f;
    float centre[2] = {};
    for (int32_t i = 0, j = count - 1; i < count; j = i++) {
        const float cross = uv[i][0] * uv[j][1] - uv[j][0] * uv[i][1];
        area += cross;
        centre[0] += (uv[i][0] + uv[j][0]) * cross;
        centre[1] += (uv[i][1] + uv[j][1]) * cross;
    }
    if (fabsf(area) < 1e-7f) {
        centre[0] = 0.0f;
        centre[1] = 0.0f;
    } else {
        area *= 3.0f;
        centre[0] /= area;
        centre[1] /= area;
    }
    for (int32_t i = 0; i < count; i++) {
        for (int32_t axis = 0; axis < 2; axis++) {
            const float diff = uv[i][axis] - centre[axis];
            uv[i][axis] -= (diff > 0.0f ? 0.5f : diff < 0.0f ? -0.5f : 0.0f);
        }
    }
}

static uint16_t M_PackCoord(float v)
{
    const float max = 256.0f - 1.0f / 255.0f;
    v = v < 0.0f ? 0.0f : v > max ? max : v;
    const int32_t whole = (int32_t)v;
    const int32_t frac = (int32_t)floorf(fmodf(v, 1.0f) * 255.0f);
    return (uint16_t)((whole << 8) + frac);
}

static bool M_BuildObjectTexture(
    M_CTX *const ctx, const int32_t page_key, const int32_t count,
    const float uv_in[4][2], const int32_t blend, M_OBJTEX *const out)
{
    if (M_FindPage(ctx, page_key) == nullptr) {
        return M_Fail(ctx, "a polygon names the texture %d", page_key);
    }

    float uv[4][2] = {};
    float min[2] = { 1e9f, 1e9f };
    float max[2] = { -1e9f, -1e9f };
    for (int32_t i = 0; i < count; i++) {
        for (int32_t axis = 0; axis < 2; axis++) {
            const float v = uv_in[i][axis];
            uv[i][axis] = v < 0.0f ? 0.0f : v > 256.0f ? 256.0f : v;
            min[axis] = uv[i][axis] < min[axis] ? uv[i][axis] : min[axis];
            max[axis] = uv[i][axis] > max[axis] ? uv[i][axis] : max[axis];
        }
    }

    M_AREA want = {
        .page = page_key,
        .x0 = (int32_t)floorf(min[0]),
        .y0 = (int32_t)floorf(min[1]),
        .x1 = (int32_t)ceilf(max[0]),
        .y1 = (int32_t)ceilf(max[1]),
    };
    want.x1 = want.x1 > want.x0 ? want.x1 : want.x0 + 1;
    want.y1 = want.y1 > want.y0 ? want.y1 : want.y0 + 1;
    want.x1 = want.x1 > M_TEX_SIZE ? M_TEX_SIZE : want.x1;
    want.y1 = want.y1 > M_TEX_SIZE ? M_TEX_SIZE : want.y1;
    want.x0 = want.x0 >= want.x1 ? want.x1 - 1 : want.x0;
    want.y0 = want.y0 >= want.y1 ? want.y1 - 1 : want.y0;

    M_AREA *area = nullptr;
    for (int32_t i = 0; i < ctx->area_count; i++) {
        const M_AREA *const a = &ctx->areas[i];
        if (a->page == want.page && a->x0 == want.x0 && a->y0 == want.y0
            && a->x1 == want.x1 && a->y1 == want.y1) {
            area = &ctx->areas[i];
            break;
        }
    }
    if (area == nullptr) {
        ctx->areas = M_Grow(
            ctx, ctx->areas, ctx->area_count, &ctx->area_cap,
            sizeof(*ctx->areas));
        area = &ctx->areas[ctx->area_count++];
        *area = want;
        if (!M_PlaceArea(ctx, area)) {
            return false;
        }
    }

    for (int32_t i = 0; i < count; i++) {
        uv[i][0] += (float)(area->out_x - area->x0);
        uv[i][1] += (float)(area->out_y - area->y0);
    }
    M_CorrectCoords(uv, count);

    M_OBJTEX tex = {};
    const uint16_t attribute = (uint16_t)blend;
    const uint16_t tile = (uint16_t)area->out_page;
    memcpy(tex.data + 0, &attribute, 2);
    memcpy(tex.data + 2, &tile, 2);
    for (int32_t i = 0; i < count; i++) {
        const uint16_t u = M_PackCoord(uv[i][0]);
        const uint16_t v = M_PackCoord(uv[i][1]);
        memcpy(tex.data + 6 + i * 4, &u, 2);
        memcpy(tex.data + 8 + i * 4, &v, 2);
    }
    const uint32_t extra[4] = {
        (uint32_t)area->out_x,
        (uint32_t)area->out_y,
        (uint32_t)(area->x1 - area->x0 - 1),
        (uint32_t)(area->y1 - area->y0 - 1),
    };
    memcpy(tex.data + 22, extra, 16);

    *out = tex;
    return true;
}

static bool M_AddObjectTexture(
    M_CTX *const ctx, const M_OBJTEX tex, uint16_t *const out)
{
    if (ctx->objtex_count >= 0xFFFF) {
        return M_Fail(ctx, "the mod has too many object textures");
    }
    ctx->objtexes = M_Grow(
        ctx, ctx->objtexes, ctx->objtex_count, &ctx->objtex_cap,
        sizeof(*ctx->objtexes));
    ctx->objtexes[ctx->objtex_count] = tex;
    *out = (uint16_t)ctx->objtex_count++;
    return true;
}

static bool M_FrameMatches(
    const M_ANIM_FRAME *const frame, const M_POLY *const poly,
    const int32_t variation, const bool reversed)
{
    if (frame->page_key != poly->page_key) {
        return false;
    }
    const int32_t count = poly->quad ? 4 : 3;
    for (int32_t i = 0; i < count; i++) {
        const int32_t corner =
            m_FrameCorners[variation][reversed ? count - 1 - i : i];
        for (int32_t axis = 0; axis < 2; axis++) {
            if (fabsf(frame->uv[corner][axis] - poly->uv[i][axis]) > 1e-3f) {
                return false;
            }
        }
    }
    return true;
}

static bool M_AddRange(
    M_CTX *const ctx, const int32_t set_idx, const int32_t variation,
    const bool reversed, const int32_t blend, int32_t *const out)
{
    for (int32_t i = 0; i < ctx->range_count; i++) {
        const M_ANIM_RANGE *const r = &ctx->ranges[i];
        if (r->set == set_idx && r->variation == variation
            && r->reversed == reversed && r->blend == blend) {
            *out = i;
            return true;
        }
    }

    const M_ANIM_SET *const set = &ctx->sets[set_idx];
    const int32_t count = variation == 0 ? 4 : 3;
    M_ANIM_RANGE range = {
        .set = set_idx,
        .variation = variation,
        .reversed = reversed,
        .blend = blend,
        .first = ctx->objtex_count,
    };
    for (int32_t i = 0; i < set->frame_count; i++) {
        const M_ANIM_FRAME *const frame = &set->frames[i];
        float uv[4][2] = {};
        for (int32_t j = 0; j < count; j++) {
            const int32_t corner =
                m_FrameCorners[variation][reversed ? count - 1 - j : j];
            uv[j][0] = frame->uv[corner][0];
            uv[j][1] = frame->uv[corner][1];
        }
        M_OBJTEX tex;
        if (!M_BuildObjectTexture(
                ctx, frame->page_key, count, uv, blend, &tex)) {
            return false;
        }
        tex.animated = true;
        for (int32_t j = 0; j < frame->repeat; j++) {
            uint16_t slot;
            if (!M_AddObjectTexture(ctx, tex, &slot)) {
                return false;
            }
            range.count++;
        }
    }
    ctx->ranges = M_Grow(
        ctx, ctx->ranges, ctx->range_count, &ctx->range_cap,
        sizeof(*ctx->ranges));
    *out = ctx->range_count;
    ctx->ranges[ctx->range_count++] = range;
    return true;
}

// Finds the animated texture set that has a frame with the texture area of
// the polygon, in either corner order, and gives the polygon the object
// texture of that frame.
static bool M_FindAnimatedTexture(
    M_CTX *const ctx, const M_POLY *const poly, uint16_t *const out,
    bool *const found)
{
    *found = false;
    const int32_t first = poly->quad ? 0 : 1;
    const int32_t last = poly->quad ? 0 : 4;
    for (int32_t s = 0; s < ctx->set_count; s++) {
        const M_ANIM_SET *const set = &ctx->sets[s];
        int32_t slot_offset = 0;
        for (int32_t f = 0; f < set->frame_count; f++) {
            for (int32_t v = first; v <= last; v++) {
                for (int32_t r = 0; r < 2; r++) {
                    if (!M_FrameMatches(&set->frames[f], poly, v, r != 0)) {
                        continue;
                    }
                    int32_t range_idx;
                    if (!M_AddRange(
                            ctx, s, v, r != 0, poly->blend, &range_idx)) {
                        return false;
                    }
                    *out =
                        (uint16_t)(ctx->ranges[range_idx].first + slot_offset);
                    *found = true;
                    return true;
                }
            }
            slot_offset += set->frames[f].repeat;
        }
    }
    return true;
}

static bool M_GetObjectTexture(
    M_CTX *const ctx, const M_POLY *const poly, uint16_t *const out)
{
    bool found;
    if (!M_FindAnimatedTexture(ctx, poly, out, &found)) {
        return false;
    }
    if (found) {
        return true;
    }

    M_OBJTEX tex;
    if (!M_BuildObjectTexture(
            ctx, poly->page_key, poly->quad ? 4 : 3, poly->uv, poly->blend,
            &tex)) {
        return false;
    }

    for (int32_t i = 0; i < ctx->objtex_count; i++) {
        if (!ctx->objtexes[i].animated
            && memcmp(ctx->objtexes[i].data, tex.data, sizeof(tex.data)) == 0) {
            *out = (uint16_t)i;
            return true;
        }
    }
    return M_AddObjectTexture(ctx, tex, out);
}

static bool M_ReadMesh(M_CTX *const ctx, M_CUR body, M_BLOB *const out)
{
    float centre[3] = {};
    double radius = 0.0;
    float (*positions)[3] = nullptr;
    int32_t position_count = 0;
    int32_t position_cap = 0;
    float (*normals)[3] = nullptr;
    int32_t normal_count = 0;
    int32_t normal_cap = 0;
    float *shades = nullptr;
    int32_t shade_count = 0;
    int32_t shade_cap = 0;
    int32_t light_type = 0;
    M_POLY *polys = nullptr;
    int32_t poly_count = 0;
    int32_t poly_cap = 0;

    M_CHUNK ch;
    while (M_NextChunk(&body, &ch)) {
        if (M_Is(&ch, "W2MeshSphere")) {
            M_CHUNK s;
            while (M_NextChunk(&ch.body, &s)) {
                if (M_Is(&s, "W2SphC")) {
                    M_Vec3(&s.body, centre);
                } else if (M_Is(&s, "W2SphR") && s.body.end - s.body.p >= 8) {
                    memcpy(&radius, s.body.p, 8);
                }
            }
        } else if (M_Is(&ch, "W2VrtPos")) {
            M_CHUNK s;
            while (M_NextChunk(&ch.body, &s)) {
                positions = M_Grow(
                    ctx, positions, position_count, &position_cap,
                    sizeof(*positions));
                M_Vec3(&s.body, positions[position_count++]);
            }
        } else if (M_Is(&ch, "W2VrtNorm")) {
            M_CHUNK s;
            while (M_NextChunk(&ch.body, &s)) {
                normals = M_Grow(
                    ctx, normals, normal_count, &normal_cap, sizeof(*normals));
                M_Vec3(&s.body, normals[normal_count++]);
            }
        } else if (M_Is(&ch, "W2VrtShd")) {
            M_CHUNK s;
            while (M_NextChunk(&ch.body, &s)) {
                shades = M_Grow(
                    ctx, shades, shade_count, &shade_cap, sizeof(*shades));
                float luma = 1.0f;
                if (M_Is(&s, "W2VxCol")) {
                    float v[3];
                    M_Vec3(&s.body, v);
                    luma = 0.299f * v[0] + 0.587f * v[1] + 0.114f * v[2];
                } else if (s.body.end - s.body.p >= 2) {
                    int16_t shd;
                    memcpy(&shd, s.body.p, 2);
                    luma = (8191.0f - (float)shd) / 8191.0f;
                }
                shades[shade_count++] = luma;
            }
        } else if (M_Is(&ch, "W2MeshLightType")) {
            light_type = (int32_t)M_Leb(&ch.body);
        } else if (M_Is(&ch, "W2Polys")) {
            M_CHUNK s;
            while (M_NextChunk(&ch.body, &s)) {
                const bool quad = M_Is(&s, "W2Uq") || M_Is(&s, "W2Uq2");
                const bool tri = M_Is(&s, "W2Tr") || M_Is(&s, "W2Tr2");
                if (!quad && !tri) {
                    continue;
                }
                polys =
                    M_Grow(ctx, polys, poly_count, &poly_cap, sizeof(*polys));
                M_POLY *const poly = &polys[poly_count++];
                *poly = (M_POLY) { .quad = quad };
                const int32_t n = quad ? 4 : 3;
                for (int32_t i = 0; i < n; i++) {
                    poly->idx[i] = (int32_t)M_Leb(&s.body);
                }
                poly->shine = (int32_t)M_Leb(&s.body);
                poly->page_key = (int32_t)M_Leb(&s.body);
                if (M_Is(&s, "W2Uq2") || M_Is(&s, "W2Tr2")) {
                    for (int32_t i = 0; i < 4; i++) {
                        M_Float(&s.body);
                    }
                }
                for (int32_t i = 0; i < n; i++) {
                    poly->uv[i][0] = M_Float(&s.body);
                    poly->uv[i][1] = M_Float(&s.body);
                }
                poly->blend = (int32_t)M_Leb(&s.body);
                poly->double_sided = s.body.p < s.body.end && *s.body.p != 0;
                if (s.body.failed) {
                    return M_Fail(ctx, "a polygon is damaged");
                }
            }
        }
    }
    if (body.failed) {
        return M_Fail(ctx, "a mesh is damaged");
    }

    const bool use_shades = light_type != 0;
    if (!use_shades && normal_count == 0 && position_count > 0) {
        return M_Fail(ctx, "a mesh has neither normals nor shades");
    }

    M_BUF quads = {};
    M_BUF tris = {};
    uint16_t quad_count = 0;
    uint16_t tri_count = 0;
    for (int32_t i = 0; i < poly_count; i++) {
        for (int32_t pass = 0; pass < (polys[i].double_sided ? 2 : 1); pass++) {
            M_POLY poly = polys[i];
            const int32_t n = poly.quad ? 4 : 3;
            if (pass == 1) {
                // A double-sided polygon becomes a second one that has the
                // vertices and the texture coordinates in reverse order.
                for (int32_t j = 0; j < n / 2; j++) {
                    const int32_t k = n - 1 - j;
                    const int32_t idx = poly.idx[j];
                    poly.idx[j] = poly.idx[k];
                    poly.idx[k] = idx;
                    for (int32_t axis = 0; axis < 2; axis++) {
                        const float uv = poly.uv[j][axis];
                        poly.uv[j][axis] = poly.uv[k][axis];
                        poly.uv[k][axis] = uv;
                    }
                }
            }
            uint16_t texture = 0;
            if (!M_GetObjectTexture(ctx, &poly, &texture)) {
                return false;
            }
            uint16_t effects = poly.blend == 2 ? 1 : 0;
            if (poly.shine > 0 && !use_shades) {
                effects |= 0x02;
                effects |= (uint16_t)((poly.shine > 63 ? 63 : poly.shine) << 2);
            }
            M_BUF *const buf = poly.quad ? &quads : &tris;
            for (int32_t j = 0; j < n; j++) {
                M_BufU16(ctx, buf, (uint16_t)poly.idx[j]);
            }
            M_BufU16(ctx, buf, texture);
            M_BufU16(ctx, buf, effects);
            if (poly.quad) {
                quad_count++;
            } else {
                tri_count++;
            }
        }
    }

    M_BUF buf = {};
    const int16_t head[3] = {
        M_Trunc16(centre[0]),
        M_Trunc16(-centre[1]),
        M_Trunc16(centre[2]),
    };
    M_BufPut(ctx, &buf, head, 6);
    M_BufU32(ctx, &buf, (uint32_t)(int32_t)M_Round(radius));
    M_BufU16(ctx, &buf, (uint16_t)position_count);
    for (int32_t i = 0; i < position_count; i++) {
        const int16_t v[3] = {
            M_Trunc16(positions[i][0]),
            M_Trunc16(-positions[i][1]),
            M_Trunc16(positions[i][2]),
        };
        M_BufPut(ctx, &buf, v, 6);
    }
    if (use_shades) {
        M_BufU16(ctx, &buf, (uint16_t)-position_count);
        for (int32_t i = 0; i < position_count; i++) {
            const float luma = shade_count == position_count
                ? (shades[i] > 1.0f ? 1.0f : shades[i])
                : 1.0f;
            M_BufU16(ctx, &buf, (uint16_t)M_Trunc16(8191.0f - luma * 8191.0f));
        }
    } else {
        M_BufU16(ctx, &buf, (uint16_t)normal_count);
        for (int32_t i = 0; i < normal_count; i++) {
            const float len = sqrtf(
                normals[i][0] * normals[i][0] + normals[i][1] * normals[i][1]
                + normals[i][2] * normals[i][2]);
            const float k = len > 0.0f ? 16300.0f / len : 0.0f;
            const int16_t v[3] = {
                M_Trunc16(normals[i][0] * k),
                M_Trunc16(-normals[i][1] * k),
                M_Trunc16(normals[i][2] * k),
            };
            M_BufPut(ctx, &buf, v, 6);
        }
    }
    M_BufU16(ctx, &buf, quad_count);
    M_BufPut(ctx, &buf, quads.data, quads.size);
    M_BufU16(ctx, &buf, tri_count);
    M_BufPut(ctx, &buf, tris.data, tris.size);
    M_BufU16(ctx, &buf, 0);
    M_BufU16(ctx, &buf, 0);

    out->data = buf.data;
    out->size = buf.size;
    return true;
}

static bool M_ReadKeyframe(M_CTX *const ctx, M_CUR body, M_BLOB *const out)
{
    float offset[3] = {};
    float min[3] = {};
    float max[3] = {};
    float (*angles)[3] = nullptr;
    int32_t angle_count = 0;
    int32_t angle_cap = 0;

    M_CHUNK ch;
    while (M_NextChunk(&body, &ch)) {
        if (M_Is(&ch, "W2KfOffs")) {
            M_Vec3(&ch.body, offset);
        } else if (M_Is(&ch, "W2KfBB")) {
            M_CHUNK s;
            while (M_NextChunk(&ch.body, &s)) {
                if (M_Is(&s, "W2BBMin")) {
                    M_Vec3(&s.body, min);
                } else if (M_Is(&s, "W2BBMax")) {
                    M_Vec3(&s.body, max);
                }
            }
        } else if (M_Is(&ch, "W2KfA")) {
            angles =
                M_Grow(ctx, angles, angle_count, &angle_cap, sizeof(*angles));
            M_Vec3(&ch.body, angles[angle_count++]);
        }
    }
    if (body.failed) {
        return M_Fail(ctx, "a keyframe is damaged");
    }

    // The Y axis points up in Tomb Editor and down in the level, so the
    // Y limits change sign and swap places to keep the lower limit first.
    const int16_t bounds[6] = {
        M_Trunc16(min[0]),  M_Trunc16(max[0]), M_Trunc16(-max[1]),
        M_Trunc16(-min[1]), M_Trunc16(min[2]), M_Trunc16(max[2]),
    };
    M_BUF buf = {};
    M_BufPut(ctx, &buf, bounds, 12);
    const int16_t shift[3] = {
        M_Round16(offset[0]),
        M_Round16(-offset[1]),
        M_Round16(offset[2]),
    };
    M_BufPut(ctx, &buf, shift, 6);
    M_BufU16(ctx, &buf, (uint16_t)angle_count);
    for (int32_t i = 0; i < angle_count; i++) {
        const int16_t rot[3] = {
            M_Angle10(angles[i][0], true),
            M_Angle10(angles[i][1], false),
            M_Angle10(angles[i][2], true),
        };
        M_BufPut(ctx, &buf, rot, 6);
    }
    out->data = buf.data;
    out->size = buf.size;
    return true;
}

static bool M_ReadAnim(M_CTX *const ctx, M_CUR body, M_ANIM *const anim)
{
    anim->state_id = (int32_t)M_Leb(&body);
    const int32_t end_frame = (int32_t)M_Leb(&body);
    anim->frame_rate = (int32_t)M_Leb(&body);
    anim->next_rel = (int32_t)M_Leb(&body);
    anim->next_frame_rel = (int32_t)M_Leb(&body);
    M_Leb(&body);

    float velocity[4] = {};
    M_CHUNK ch;
    while (M_NextChunk(&body, &ch)) {
        if (M_Is(&ch, "W2Kf")) {
            anim->frames = M_Grow(
                ctx, anim->frames, anim->frame_count, &anim->frame_cap,
                sizeof(*anim->frames));
            if (!M_ReadKeyframe(
                    ctx, ch.body, &anim->frames[anim->frame_count++])) {
                return false;
            }
        } else if (M_Is(&ch, "W2StCh")) {
            anim->changes = M_Grow(
                ctx, anim->changes, anim->change_count, &anim->change_cap,
                sizeof(*anim->changes));
            M_CHANGE *const change = &anim->changes[anim->change_count++];
            change->state_id = (int32_t)M_Leb(&ch.body);
            change->disp_count = 0;
            change->disp_first = anim->disp_count;
            M_CHUNK d;
            while (M_NextChunk(&ch.body, &d)) {
                if (!M_Is(&d, "W2Disp2")) {
                    continue;
                }
                anim->disps = M_Grow(
                    ctx, anim->disps, anim->disp_count, &anim->disp_cap,
                    sizeof(*anim->disps));
                M_DISP *const disp = &anim->disps[anim->disp_count++];
                disp->in = (int32_t)M_Leb(&d.body);
                disp->out = (int32_t)M_Leb(&d.body);
                disp->next_anim = (int32_t)M_Leb(&d.body);
                disp->next_frame = (int32_t)M_Leb(&d.body);
                change->disp_count++;
            }
        } else if (M_Is(&ch, "W2Cmd2")) {
            const int32_t type = (int32_t)M_Leb(&ch.body);
            const int32_t n = M_CommandParams(type);
            if (n < 0) {
                return M_Fail(ctx, "unknown animation command %d", type);
            }
            int32_t params[3];
            for (int32_t i = 0; i < 3; i++) {
                params[i] = (int32_t)M_Leb(&ch.body);
            }
            anim->words = M_Grow(
                ctx, anim->words, anim->word_count + 4, &anim->word_cap,
                sizeof(*anim->words));
            anim->words[anim->word_count++] = (int16_t)type;
            for (int32_t i = 0; i < n; i++) {
                anim->words[anim->word_count++] = (int16_t)params[i];
            }
            anim->command_count++;
        } else if (M_Is(&ch, "W2AniV")) {
            for (int32_t i = 0; i < 4; i++) {
                velocity[i] = M_Float(&ch.body);
            }
        }
    }
    if (body.failed) {
        return M_Fail(ctx, "an animation is damaged");
    }

    const int32_t keys = anim->frame_count;
    const int32_t rate = anim->frame_rate;
    anim->speed = (int32_t)nearbyintf(velocity[0] * 65536.0f);
    anim->lat_speed = (int32_t)nearbyintf(velocity[2] * 65536.0f);
    if (keys != 0 && rate != 0) {
        const float span = (float)((keys > 1 ? keys - 1 : 1) * rate);
        anim->accel =
            (int32_t)nearbyintf((velocity[1] - velocity[0]) / span * 65536.0f);
        anim->lat_accel =
            (int32_t)nearbyintf((velocity[3] - velocity[2]) / span * 65536.0f);
    }

    const int32_t frame_count = keys == 0 ? 0 : end_frame + 1;
    anim->frame_start = ctx->frame_base;
    anim->end_frame = frame_count == 0 ? 0 : frame_count - 1;
    ctx->frame_base += frame_count < 0 ? 0 : frame_count;

    int32_t most_angles = 0;
    for (int32_t i = 0; i < keys; i++) {
        uint16_t angles = 0;
        memcpy(&angles, anim->frames[i].data + 18, 2);
        most_angles = angles > most_angles ? angles : most_angles;
    }
    anim->frame_size = 10 + 2 * most_angles;
    anim->frame_offset = ctx->frames_total;
    ctx->frames_total += keys;
    anim->state_change_offset = ctx->changes_total;
    ctx->changes_total += anim->change_count;
    anim->anim_command = ctx->words_total;
    ctx->words_total += anim->word_count;

    for (int32_t i = 0; i < anim->word_count;) {
        const int32_t type = anim->words[i];
        if (type == 5 || type == 6) {
            anim->words[i + 1] =
                (int16_t)(anim->words[i + 1] + anim->frame_start);
        }
        i += 1 + M_CommandParams(type);
    }
    return true;
}

// Adds a mesh to the pointer table and returns the slot that holds it. A mesh
// with the same bytes as an earlier one shares its place in the mesh block.
static int32_t M_AddMeshPointer(M_CTX *const ctx, const M_BLOB blob)
{
    uint32_t offset = ctx->mesh_bytes;
    bool found = false;
    for (int32_t k = 0; k < ctx->seen_count; k++) {
        if (ctx->seen[k].blob.size == blob.size
            && memcmp(ctx->seen[k].blob.data, blob.data, blob.size) == 0) {
            offset = ctx->seen[k].offset;
            found = true;
            break;
        }
    }
    if (!found) {
        ctx->seen = M_Grow(
            ctx, ctx->seen, ctx->seen_count, &ctx->seen_cap,
            sizeof(*ctx->seen));
        ctx->seen[ctx->seen_count++] =
            (M_SEEN_MESH) { .blob = blob, .offset = offset };
        ctx->mesh_bytes += (uint32_t)blob.size;
    }
    ctx->ptr_list = M_Grow(
        ctx, ctx->ptr_list, ctx->ptr_count, &ctx->ptr_cap,
        sizeof(*ctx->ptr_list));
    ctx->ptr_list[ctx->ptr_count] = offset;
    return ctx->ptr_count++;
}

static bool M_ReadMoveable(M_CTX *const ctx, M_CUR body, M_MOVEABLE *const mv)
{
    mv->kind = 0;
    mv->id = (int32_t)M_Leb(&body);
    const int32_t first_anim = ctx->anim_count;
    ctx->frame_base = 0;

    M_CHUNK ch;
    while (M_NextChunk(&body, &ch)) {
        if (M_Is(&ch, "W2Mesh")) {
            mv->meshes = M_Grow(
                ctx, mv->meshes, mv->mesh_count, &mv->mesh_cap,
                sizeof(*mv->meshes));
            if (!M_ReadMesh(ctx, ch.body, &mv->meshes[mv->mesh_count++])) {
                return false;
            }
        } else if (M_Is(&ch, "W2Bone2")) {
            M_CUR *const b = &ch.body;
            M_BONE bone = { .flags = (uint32_t)M_Leb(b), .present = true };
            const int32_t name_len = M_Int32(b);
            if (b->failed || name_len < 0 || b->end - b->p < name_len) {
                return M_Fail(ctx, "a bone is damaged");
            }
            b->p += name_len;
            M_CHUNK s;
            while (M_NextChunk(b, &s)) {
                if (M_Is(&s, "W2BoneTrans")) {
                    float v[3];
                    M_Vec3(&s.body, v);
                    bone.x = (int32_t)v[0];
                    bone.y = (int32_t)-v[1];
                    bone.z = (int32_t)v[2];
                }
            }
            mv->bones = M_Grow(
                ctx, mv->bones, mv->bone_count, &mv->bone_cap,
                sizeof(*mv->bones));
            mv->bones[mv->bone_count++] = bone;
        } else if (M_Is(&ch, "W2Ani3")) {
            ctx->anims = M_Grow(
                ctx, ctx->anims, ctx->anim_count, &ctx->anim_cap,
                sizeof(*ctx->anims));
            M_ANIM *const anim = &ctx->anims[ctx->anim_count];
            *anim = (M_ANIM) { .index = ctx->anim_count,
                               .owner_first = first_anim };
            ctx->anim_count++;
            if (!M_ReadAnim(ctx, ch.body, anim)) {
                return false;
            }
        }
    }
    if (body.failed) {
        return M_Fail(ctx, "a moveable is damaged");
    }

    mv->num_meshes = (uint16_t)mv->mesh_count;
    mv->start_mesh = (uint16_t)ctx->ptr_count;
    mv->mesh_tree = (uint32_t)(ctx->bones_total * 4);
    ctx->bones_total += mv->bone_count > 0 ? mv->bone_count - 1 : 0;
    const bool has_anims = ctx->anim_count > first_anim;
    mv->animation = has_anims ? (uint16_t)first_anim : 0xFFFF;
    // A moveable with meshes and no animations still needs frame data to be
    // drawn, so it uses the first frame of the file.
    mv->frame_offset = has_anims ? (uint32_t)ctx->anims[first_anim].frame_offset
        : mv->mesh_count > 0     ? 0
                                 : 0xFFFFFFFF;

    for (int32_t i = 0; i < mv->mesh_count; i++) {
        M_AddMeshPointer(ctx, mv->meshes[i]);
    }
    return true;
}

static int M_CompareKeys(const void *const a, const void *const b)
{
    const uint32_t x = *(const uint32_t *)a;
    const uint32_t y = *(const uint32_t *)b;
    return x < y ? -1 : x > y ? 1 : 0;
}

static uint32_t M_ColourKey(const uint8_t *const px, const uint32_t mask)
{
    return ((uint32_t)px[0] | ((uint32_t)px[1] << 8) | ((uint32_t)px[2] << 16))
        & mask;
}

// Palettizes the packed pages. Index 0 is transparent. The other indices
// name the exact colours of the pages or, when there are more than 255, those
// colours merged to the high bits that they share.
static void M_Palettize(M_CTX *const ctx)
{
    const int32_t page_size = M_TEX_SIZE * M_TEX_SIZE;
    const int32_t total = ctx->out_page_count * page_size;
    ctx->out_indexed = M_Alloc(ctx, (size_t)total + 1);
    uint32_t *const keys = M_Alloc(ctx, sizeof(uint32_t) * ((size_t)total + 1));
    int32_t unique = 0;
    uint32_t mask = 0xFFFFFF;
    for (int32_t shift = 0; shift < 8; shift++) {
        const uint32_t channel = (0xFFu << shift) & 0xFFu;
        mask = channel | (channel << 8) | (channel << 16);
        int32_t n = 0;
        for (int32_t i = 0; i < total; i++) {
            const uint8_t *const px =
                ctx->out_pages[i / page_size] + (i % page_size) * 4;
            if (px[3] != 0) {
                keys[n++] = M_ColourKey(px, mask);
            }
        }
        qsort(keys, (size_t)n, sizeof(*keys), M_CompareKeys);
        unique = 0;
        for (int32_t i = 0; i < n; i++) {
            if (i == 0 || keys[i] != keys[i - 1]) {
                keys[unique++] = keys[i];
            }
        }
        if (unique <= 255) {
            break;
        }
    }

    uint32_t sums[256][3] = {};
    uint32_t counts[256] = {};
    for (int32_t i = 0; i < total; i++) {
        const uint8_t *const px =
            ctx->out_pages[i / page_size] + (i % page_size) * 4;
        if (px[3] == 0) {
            continue;
        }
        const uint32_t key = M_ColourKey(px, mask);
        const uint32_t *const hit =
            bsearch(&key, keys, (size_t)unique, sizeof(*keys), M_CompareKeys);
        const int32_t index = (int32_t)(hit - keys) + 1;
        ctx->out_indexed[i] = (uint8_t)index;
        for (int32_t c = 0; c < 3; c++) {
            sums[index][c] += px[c];
        }
        counts[index]++;
    }
    for (int32_t i = 1; i <= unique && i < 256; i++) {
        for (int32_t c = 0; c < 3; c++) {
            ctx->palette[i][c] = (uint8_t)(sums[i][c] / counts[i]);
        }
    }
}

static bool M_Wanted(
    const M_CTX *const ctx, const INJECT2_WAD2_KIND kind, const int32_t id,
    int32_t *const target)
{
    *target = id;
    if (ctx->slot_count == 0) {
        return true;
    }
    for (int32_t i = 0; i < ctx->slot_count; i++) {
        const INJECT2_WAD2_SLOT *const slot = &ctx->slots[i];
        if (slot->slot == id
            && (slot->kind == kind
                || (kind == INJECT2_WAD2_SPRITE_SEQUENCE
                    && slot->kind == INJECT2_WAD2_SPRITE_SEQUENCE_2D))) {
            *target = slot->target;
            return true;
        }
    }
    return false;
}

static bool M_IsInserted(const M_CTX *const ctx, const int32_t id)
{
    for (int32_t i = 0; i < ctx->slot_count; i++) {
        const INJECT2_WAD2_SLOT *const slot = &ctx->slots[i];
        if (slot->kind == INJECT2_WAD2_MOVEABLE && slot->slot == id) {
            return slot->insert;
        }
    }
    return false;
}

static bool M_IsSymbol(const M_CTX *const ctx, const int32_t id)
{
    for (int32_t i = 0; i < ctx->slot_count; i++) {
        const INJECT2_WAD2_SLOT *const slot = &ctx->slots[i];
        if (slot->kind == INJECT2_WAD2_MOVEABLE && slot->slot == id) {
            return slot->symbol;
        }
    }
    return false;
}

static bool M_ReadStatic(M_CTX *const ctx, M_CUR body, M_STATIC *const st)
{
    bool has_mesh = false;
    float box[2][2][3] = {};
    M_CHUNK ch;
    while (M_NextChunk(&body, &ch)) {
        if (M_Is(&ch, "W2Mesh")) {
            if (!M_ReadMesh(ctx, ch.body, &st->mesh_blob)) {
                return false;
            }
            has_mesh = true;
        } else if (M_Is(&ch, "W2StaticVB") || M_Is(&ch, "W2StaticCB")) {
            float (*const b)[3] = box[M_Is(&ch, "W2StaticVB") ? 0 : 1];
            M_CHUNK s;
            while (M_NextChunk(&ch.body, &s)) {
                if (M_Is(&s, "W2BBMin")) {
                    M_Vec3(&s.body, b[0]);
                } else if (M_Is(&s, "W2BBMax")) {
                    M_Vec3(&s.body, b[1]);
                }
            }
        }
    }
    if (body.failed || !has_mesh) {
        return M_Fail(ctx, "a static is damaged or has no mesh");
    }

    // Tomb Editor writes the boxes with the vertical axis mirrored, and sets
    // the flags of the games before TR4 from the boxes; the later games keep
    // the flags of the file.
    for (int32_t i = 0; i < 2; i++) {
        int16_t *const out = i == 0 ? st->vis : st->col;
        for (int32_t axis = 0; axis < 3; axis++) {
            const float sign = axis == 1 ? -1.0f : 1.0f;
            out[axis * 2] = M_Trunc16(sign * box[i][0][axis]);
            out[axis * 2 + 1] = M_Trunc16(sign * box[i][1][axis]);
        }
    }
    const float *const col = &box[1][0][0];
    const float *const vis = &box[0][0][0];
    bool col_zero = true;
    bool vis_zero = true;
    for (int32_t i = 0; i < 6; i++) {
        col_zero = col_zero && col[i] == 0.0f;
        vis_zero = vis_zero && vis[i] == 0.0f;
    }
    if (!ctx->after_tr3) {
        st->flags = (uint16_t)((col_zero ? 1 : 0) | (vis_zero ? 0 : 2));
    }
    st->mesh = (uint16_t)M_AddMeshPointer(ctx, st->mesh_blob);
    return true;
}

static int M_CompareImages(const void *const a, const void *const b)
{
    const M_SPRITE_IMAGE *const x = *(const M_SPRITE_IMAGE *const *)a;
    const M_SPRITE_IMAGE *const y = *(const M_SPRITE_IMAGE *const *)b;
    const int32_t xh = x->width > x->height ? x->width : x->height;
    const int32_t yh = y->width > y->height ? y->width : y->height;
    if (xh != yh) {
        return xh > yh ? -1 : 1;
    }
    const int32_t xa = x->width * x->height;
    const int32_t ya = y->width * y->height;
    if (xa != ya) {
        return xa > ya ? -1 : 1;
    }
    return x->key < y->key ? -1 : x->key > y->key ? 1 : 0;
}

static int32_t M_FindImage(const M_CTX *const ctx, const int32_t key)
{
    for (int32_t i = 0; i < ctx->image_count; i++) {
        if (ctx->images[i].key == key) {
            return i;
        }
    }
    return -1;
}

static bool M_SameImage(
    const M_SPRITE_IMAGE *const a, const M_SPRITE_IMAGE *const b)
{
    return a->width == b->width && a->height == b->height
        && memcmp(a->bgra, b->bgra, (size_t)a->width * a->height * 4) == 0;
}

// Packs the images of the selected sprite sequences into pages and writes
// their sprite textures and sequences, one sprite texture for each sprite of
// each sequence. Equal images share one place in a page, and the first image
// starts a new page.
static bool M_BuildSprites(M_CTX *const ctx)
{
    M_SPRITE_IMAGE **uniq = nullptr;
    int32_t uniq_count = 0;
    int32_t uniq_cap = 0;
    for (int32_t i = 0; i < ctx->sequence_count; i++) {
        const M_SPRITE_SEQUENCE *const seq = &ctx->sequences[i];
        for (int32_t j = 0; j < seq->count; j++) {
            M_SPRITE_IMAGE *const image = &ctx->images[seq->images[j]];
            bool seen = false;
            for (int32_t k = 0; k < uniq_count; k++) {
                seen = seen || M_SameImage(uniq[k], image);
            }
            if (!seen) {
                uniq = M_Grow(ctx, uniq, uniq_count, &uniq_cap, sizeof(*uniq));
                uniq[uniq_count++] = image;
            }
        }
    }
    qsort(uniq, (size_t)uniq_count, sizeof(*uniq), M_CompareImages);

    for (int32_t i = 0; i < uniq_count; i++) {
        M_SPRITE_IMAGE *const image = uniq[i];
        if (!ctx->sprites_started) {
            ctx->shelf_x = M_TEX_SIZE;
            ctx->shelf_y = M_TEX_SIZE;
            ctx->shelf_h = 0;
            ctx->sprites_started = true;
        }
        if (!M_Reserve(
                ctx, image->width, image->height, &image->page, &image->x,
                &image->y)) {
            return false;
        }
        image->placed = true;
        uint8_t *const dst = ctx->out_pages[image->page];
        for (int32_t y = 0; y < image->height; y++) {
            for (int32_t x = 0; x < image->width; x++) {
                const uint8_t *const in =
                    image->bgra + ((size_t)y * image->width + x) * 4;
                uint8_t *const out = dst
                    + ((size_t)(image->y + y) * M_TEX_SIZE + image->x + x) * 4;
                out[0] = in[2];
                out[1] = in[1];
                out[2] = in[0];
                out[3] = in[3];
            }
        }
    }

    for (int32_t i = 0; i < ctx->sequence_count; i++) {
        const M_SPRITE_SEQUENCE *const seq = &ctx->sequences[i];
        for (int32_t j = 0; j < seq->count; j++) {
            const M_SPRITE_IMAGE *const image = &ctx->images[seq->images[j]];
            const M_SPRITE_IMAGE *place = image;
            for (int32_t k = 0; k < uniq_count; k++) {
                if (M_SameImage(uniq[k], image)) {
                    place = uniq[k];
                    break;
                }
            }
            uint8_t *const raw = M_Alloc(ctx, 16);
            const uint16_t page = (uint16_t)place->page;
            // The games after TR3 leave out the fraction of the last pixel.
            const int32_t fraction = ctx->after_tr3 ? 0 : 255;
            const uint16_t width =
                (uint16_t)((image->width - 1) * 256 + fraction);
            const uint16_t height =
                (uint16_t)((image->height - 1) * 256 + fraction);
            const int16_t sides[4] = { (int16_t)image->sides[0],
                                       (int16_t)image->sides[1],
                                       (int16_t)image->sides[2],
                                       (int16_t)image->sides[3] };
            memcpy(raw, &page, 2);
            raw[2] = (uint8_t)place->x;
            raw[3] = (uint8_t)place->y;
            memcpy(raw + 4, &width, 2);
            memcpy(raw + 6, &height, 2);
            memcpy(raw + 8, sides, 8);
            ctx->sprites = M_Grow(
                ctx, ctx->sprites, ctx->sprite_count, &ctx->sprite_cap,
                sizeof(*ctx->sprites));
            ctx->sprites[ctx->sprite_count++] = raw;
        }
        uint8_t *const raw = M_Alloc(ctx, 12);
        const int32_t kind = seq->kind;
        const int16_t length = (int16_t)-seq->count;
        memcpy(raw, &kind, 4);
        memcpy(raw + 4, &seq->id, 4);
        memcpy(raw + 8, &length, 2);
        ctx->seqs = M_Grow(
            ctx, ctx->seqs, ctx->seq_count, &ctx->seq_cap, sizeof(*ctx->seqs));
        ctx->seqs[ctx->seq_count++] = raw;
    }
    return true;
}

static bool M_ReadSprites(M_CTX *const ctx, M_CUR body)
{
    M_CHUNK t;
    int32_t next_key = 0;
    while (M_NextChunk(&body, &t)) {
        if (!M_Is(&t, "W2Spr")) {
            continue;
        }
        M_SPRITE_IMAGE image = {};
        image.width = (int32_t)M_Leb(&t.body);
        image.height = (int32_t)M_Leb(&t.body);
        image.key = next_key;
        M_CHUNK s;
        while (M_NextChunk(&t.body, &s)) {
            if (M_Is(&s, "W2Index")) {
                image.key = (int32_t)M_Leb(&s.body);
            } else if (M_Is(&s, "W2TxtData")) {
                image.bgra = s.body.p;
                if (image.width < 1 || image.height < 1
                    || s.body.end - s.body.p
                        != (ptrdiff_t)image.width * image.height * 4) {
                    return M_Fail(ctx, "a sprite is damaged");
                }
            } else if (M_Is(&s, "W2SprSides") && s.body.end - s.body.p >= 16) {
                memcpy(image.sides, s.body.p, 16);
            }
        }
        if (image.bgra == nullptr || t.body.failed) {
            return M_Fail(ctx, "a sprite holds no pixels");
        }
        next_key = image.key + 1;
        ctx->images = M_Grow(
            ctx, ctx->images, ctx->image_count, &ctx->image_cap,
            sizeof(*ctx->images));
        ctx->images[ctx->image_count++] = image;
    }
    return !body.failed;
}

static bool M_ReadSequences(M_CTX *const ctx, M_CUR body)
{
    M_CHUNK t;
    while (M_NextChunk(&body, &t)) {
        if (!M_Is(&t, "W2SpriteSeq")) {
            continue;
        }
        const int32_t id = (int32_t)M_Leb(&t.body);
        int32_t target;
        if (!M_Wanted(ctx, INJECT2_WAD2_SPRITE_SEQUENCE, id, &target)) {
            continue;
        }
        M_SPRITE_SEQUENCE seq = { .id = target };
        for (int32_t i = 0; i < ctx->slot_count; i++) {
            if (ctx->slots[i].slot == id
                && ctx->slots[i].kind == INJECT2_WAD2_SPRITE_SEQUENCE_2D) {
                seq.kind = 1;
            }
        }
        M_CHUNK s;
        while (M_NextChunk(&t.body, &s)) {
            if (!M_Is(&s, "W2SpritePtr")) {
                continue;
            }
            seq.images = M_Grow(
                ctx, seq.images, seq.count, &seq.cap, sizeof(*seq.images));
            const int32_t index = M_FindImage(ctx, (int32_t)M_Leb(&s.body));
            if (index < 0) {
                return M_Fail(ctx, "a sequence names a sprite that is missing");
            }
            seq.images[seq.count++] = index;
        }
        ctx->sequences = M_Grow(
            ctx, ctx->sequences, ctx->sequence_count, &ctx->sequence_cap,
            sizeof(*ctx->sequences));
        ctx->sequences[ctx->sequence_count++] = seq;
    }
    return !body.failed;
}

// Reads the sets of animated textures that play as frames. Tomb Editor also
// has sets of other types, which the game cannot play, so those are skipped.
static bool M_ReadAnimSets(M_CTX *const ctx, M_CUR body)
{
    M_CHUNK t;
    while (M_NextChunk(&body, &t)) {
        if (!M_Is(&t, "W2AnimatedTextureSet")) {
            continue;
        }
        M_ANIM_SET set = {};
        int64_t type = 0;
        M_CHUNK s;
        while (M_NextChunk(&t.body, &s)) {
            if (M_Is(&s, "W2AnimatedTextureSetType")) {
                type = M_Leb(&s.body);
            } else if (M_Is(&s, "W2Frames")) {
                M_CHUNK f;
                while (M_NextChunk(&s.body, &f)) {
                    if (!M_Is(&f, "W2Frame")) {
                        continue;
                    }
                    set.frames = M_Grow(
                        ctx, set.frames, set.frame_count, &set.frame_cap,
                        sizeof(*set.frames));
                    M_ANIM_FRAME *const frame = &set.frames[set.frame_count++];
                    frame->page_key = (int32_t)M_Leb(&f.body);
                    for (int32_t i = 0; i < 4; i++) {
                        frame->uv[i][0] = M_Float(&f.body);
                        frame->uv[i][1] = M_Float(&f.body);
                    }
                    const int64_t repeat = M_Leb(&f.body);
                    frame->repeat = repeat < 1 ? 1
                        : repeat > 0xFFFF      ? 0xFFFF
                                               : repeat;
                    if (f.body.failed) {
                        return M_Fail(ctx, "an animated texture is damaged");
                    }
                }
            }
        }
        if (t.body.failed) {
            return M_Fail(ctx, "an animated texture set is damaged");
        }
        if (type != 0 || set.frame_count == 0) {
            continue;
        }
        ctx->sets = M_Grow(
            ctx, ctx->sets, ctx->set_count, &ctx->set_cap, sizeof(*ctx->sets));
        ctx->sets[ctx->set_count++] = set;
    }
    return !body.failed;
}

static bool M_BuildAnimTextureAdds(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    for (int32_t i = 0; i < ctx->range_count; i++) {
        const M_ANIM_RANGE *const range = &ctx->ranges[i];
        M_BufU32(ctx, out, (uint32_t)range->count);
        for (int32_t j = 0; j < range->count; j++) {
            M_BufU16(ctx, out, (uint16_t)(range->first + j));
        }
    }
    *count = (uint32_t)ctx->range_count;
    return true;
}

static bool M_ReadFile(
    M_CTX *const ctx, const uint8_t *const data, const size_t size)
{
    if (size < 9 || memcmp(data, "WAD2", 4) != 0) {
        return M_Fail(ctx, "not a wad2 file");
    }
    M_CUR file = { .p = data + 8, .end = data + size };

    M_CUR scan = file;
    M_CHUNK sc;
    while (M_NextChunk(&scan, &sc)) {
        if (M_Is(&sc, "W2AnimatedTextureSets")
            && !M_ReadAnimSets(ctx, sc.body)) {
            return false;
        }
    }

    M_CHUNK ch;
    while (M_NextChunk(&file, &ch)) {
        if (M_Is(&ch, "W2SuggestedGameVersion")) {
            const int64_t version = M_Leb(&ch.body);
            ctx->after_tr3 = version == 4 || version == 5 || version >= 14;
        } else if (M_Is(&ch, "W2Textures")) {
            M_CHUNK t;
            while (M_NextChunk(&ch.body, &t)) {
                if (!M_Is(&t, "W2Txt")) {
                    continue;
                }
                M_PAGE page = { .key = ctx->page_count };
                const int64_t width = M_Leb(&t.body);
                const int64_t height = M_Leb(&t.body);
                M_CHUNK s;
                while (M_NextChunk(&t.body, &s)) {
                    if (M_Is(&s, "W2Index")) {
                        page.key = (int32_t)M_Leb(&s.body);
                    } else if (M_Is(&s, "W2TxtData")) {
                        if (width < 1 || width > M_TEX_SIZE || height < 1
                            || height > M_TEX_SIZE
                            || s.body.end - s.body.p != width * height * 4) {
                            return M_Fail(
                                ctx, "a texture is larger than 256x256 pixels");
                        }
                        if (width == M_TEX_SIZE && height == M_TEX_SIZE) {
                            page.rgba = s.body.p;
                        } else {
                            uint8_t *const padded =
                                M_Alloc(ctx, M_TEX_SIZE * M_TEX_SIZE * 4);
                            for (int32_t y = 0; y < height; y++) {
                                memcpy(
                                    padded + y * M_TEX_SIZE * 4,
                                    s.body.p + y * width * 4, width * 4);
                            }
                            page.rgba = padded;
                        }
                    }
                }
                if (page.rgba == nullptr) {
                    return M_Fail(ctx, "a texture holds no pixels");
                }
                ctx->pages = M_Grow(
                    ctx, ctx->pages, ctx->page_count, &ctx->page_cap,
                    sizeof(*ctx->pages));
                ctx->pages[ctx->page_count++] = page;
            }
        } else if (M_Is(&ch, "W2Moveables")) {
            M_CHUNK t;
            while (M_NextChunk(&ch.body, &t)) {
                if (!M_Is(&t, "W2Moveable")) {
                    continue;
                }
                M_CUR peek = t.body;
                const int32_t id = (int32_t)M_Leb(&peek);
                int32_t target;
                if (!M_Wanted(ctx, INJECT2_WAD2_MOVEABLE, id, &target)) {
                    continue;
                }
                ctx->moveables = M_Grow(
                    ctx, ctx->moveables, ctx->moveable_count,
                    &ctx->moveable_cap, sizeof(*ctx->moveables));
                M_MOVEABLE *const mv = &ctx->moveables[ctx->moveable_count++];
                if (!M_ReadMoveable(ctx, t.body, mv)) {
                    return false;
                }
                mv->id = target;
                mv->kind = M_IsSymbol(ctx, id) ? 3 : 0;
                if (mv->animation == 0xFFFF && mv->mesh_count > 0
                    && M_IsInserted(ctx, id)) {
                    mv->frame_offset = 0xFFFFFFFF;
                }
            }
        } else if (M_Is(&ch, "W2Statics")) {
            M_CHUNK t;
            while (M_NextChunk(&ch.body, &t)) {
                if (!M_Is(&t, "W2Static2")) {
                    continue;
                }
                M_CUR peek = t.body;
                int32_t target;
                if (!M_Wanted(
                        ctx, INJECT2_WAD2_STATIC, (int32_t)M_Leb(&peek),
                        &target)) {
                    continue;
                }
                ctx->statics = M_Grow(
                    ctx, ctx->statics, ctx->static_count, &ctx->static_cap,
                    sizeof(*ctx->statics));
                M_STATIC *const st = &ctx->statics[ctx->static_count++];
                *st = (M_STATIC) { .id = (uint32_t)target };
                M_Leb(&t.body);
                st->flags = (uint16_t)M_Leb(&t.body);
                if (!M_ReadStatic(ctx, t.body, st)) {
                    return false;
                }
            }
        } else if (M_Is(&ch, "W2Sprites")) {
            if (!M_ReadSprites(ctx, ch.body)) {
                return false;
            }
        } else if (M_Is(&ch, "W2SpriteSequences")) {
            if (!M_ReadSequences(ctx, ch.body)) {
                return false;
            }
        }
    }
    if (file.failed) {
        return M_Fail(ctx, "the wad2 file is damaged");
    }

    if (!M_BuildSprites(ctx)) {
        return false;
    }

    M_BUF tex = {};
    for (int32_t i = 0; i < ctx->objtex_count; i++) {
        M_BufPut(ctx, &tex, ctx->objtexes[i].data, 38);
    }
    ctx->objtex = tex.data;
    ctx->objtex_size = tex.size;
    ctx->ptrs = (const uint8_t *)ctx->ptr_list;
    ctx->ptrs_size = (size_t)ctx->ptr_count * 4;
    M_Palettize(ctx);
    return true;
}

static bool M_BuildPalette(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    M_BufPut(ctx, out, ctx->palette, sizeof(ctx->palette));
    *count = 256;
    return true;
}

static bool M_BuildPages(
    M_CTX *const ctx, M_BUF *const out, uint32_t *const count)
{
    for (int32_t i = 0; i < ctx->out_page_count; i++) {
        M_BufPut(ctx, out, ctx->out_pages[i], M_TEX_SIZE * M_TEX_SIZE * 4);
    }
    M_BufPut(
        ctx, out, ctx->out_indexed,
        (size_t)ctx->out_page_count * M_TEX_SIZE * M_TEX_SIZE);
    *count = (uint32_t)ctx->out_page_count;
    return true;
}

static bool M_BuildBlock(
    M_CTX *const ctx, const int32_t chunk_type, const int32_t block_type,
    M_BUF *const out, uint32_t *const count)
{
    *count = 0;
    switch (block_type) {
    case 0:
        return M_BuildPalette(ctx, out, count);
    case 1:
        return M_BuildPages(ctx, out, count);
    case 2:
        M_BufPut(ctx, out, ctx->objtex, ctx->objtex_size);
        *count = (uint32_t)(ctx->objtex_size / 38);
        return true;
    case 3:
        for (int32_t i = 0; i < ctx->sprite_count; i++) {
            M_BufPut(ctx, out, ctx->sprites[i], 16);
        }
        *count = (uint32_t)ctx->sprite_count;
        return true;
    case 4:
        for (int32_t i = 0; i < ctx->seq_count; i++) {
            M_BufPut(ctx, out, ctx->seqs[i], 12);
        }
        *count = (uint32_t)ctx->seq_count;
        return true;
    case 5:
        return M_BuildMeshes(ctx, out, count);
    case 6:
        M_BufPut(ctx, out, ctx->ptrs, ctx->ptrs_size);
        *count = (uint32_t)(ctx->ptrs_size / 4);
        return true;
    case 7:
        return M_BuildChanges(ctx, out, count);
    case 8:
        return M_BuildRanges(ctx, out, count);
    case 9:
        return M_BuildCommands(ctx, out, count);
    case 10:
        return M_BuildBones(ctx, out, count);
    case 11:
        return M_BuildFrames(ctx, out, count);
    case 12:
        return M_BuildAnims(ctx, out, count);
    case 13:
        return M_BuildObjects(ctx, out, count);
    case 29:
        return M_BuildStatics(ctx, out, count);
    case 42:
        return M_BuildAnimTextureAdds(ctx, out, count);
    default:
        return M_Fail(
            ctx, "unknown block %d of chunk %d", block_type, chunk_type);
    }
}

RESULT Wad2_Expand(
    const uint8_t *const data, const size_t size,
    const INJECT2_WAD2_SLOT *const slots, const int32_t slot_count,
    INJECT2_WAD2_BLOCK **const out_blocks, int32_t *const out_count,
    char **const error)
{
    *out_blocks = nullptr;
    *out_count = 0;
    M_CTX *const ctx = Memory_Alloc(sizeof(M_CTX));
    INJECT2_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;

    ctx->slots = slots;
    ctx->slot_count = slot_count;
    static const uint8_t m_BlockOrder[] = {
        0, 0, 0, 1, 1, 2,  1, 3,  1, 4,  2, 6,  2, 5,  3, 7,
        3, 8, 3, 9, 3, 10, 3, 11, 3, 12, 4, 13, 4, 29, 6, 42,
    };
    bool ok = M_ReadFile(ctx, data, size) && M_SortAnims(ctx);
    if (ok) {
        count = (int32_t)(sizeof(m_BlockOrder) / 2);
        blocks = Memory_Alloc(sizeof(INJECT2_WAD2_BLOCK) * (size_t)(count + 1));
        for (int32_t i = 0; ok && i < count; i++) {
            M_BUF buf = {};
            blocks[i].chunk_type = m_BlockOrder[i * 2];
            blocks[i].block_type = m_BlockOrder[i * 2 + 1];
            ok = M_BuildBlock(
                ctx, blocks[i].chunk_type, blocks[i].block_type, &buf,
                &blocks[i].count);
            if (ok) {
                blocks[i].data = Memory_Alloc(buf.size + 1);
                memcpy(blocks[i].data, buf.data, buf.size);
                blocks[i].size = buf.size;
            }
        }
        if (ok) {
            int32_t kept = 0;
            for (int32_t i = 0; i < count; i++) {
                if (blocks[i].count == 0) {
                    Memory_FreePointer(&blocks[i].data);
                } else {
                    blocks[kept++] = blocks[i];
                }
            }
            memset(&blocks[kept], 0, sizeof(*blocks) * (size_t)(count - kept));
            count = kept;
        }
    }

    if (ok) {
        *out_blocks = blocks;
        *out_count = count;
    } else {
        if (error != nullptr) {
            *error = ctx->error;
            ctx->error = nullptr;
        }
        Wad2_FreeBlocks(blocks, count);
    }
    Memory_FreePointer(&ctx->error);
    M_ALLOC *a = ctx->allocs;
    while (a != nullptr) {
        M_ALLOC *const next = a->next;
        Memory_Free(a);
        a = next;
    }
    Memory_Free(ctx);
    return ok ? OK : ERR;
}

void Wad2_FreeBlocks(INJECT2_WAD2_BLOCK *const blocks, const int32_t count)
{
    if (blocks == nullptr) {
        return;
    }
    for (int32_t i = 0; i < count; i++) {
        Memory_FreePointer(&blocks[i].data);
    }
    Memory_Free(blocks);
}
