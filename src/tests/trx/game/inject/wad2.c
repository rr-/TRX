#include <harness/harness.h>

#include <trx/core/memory.h>
#include <trx/game/inject/wad2.h>

#include <string.h>

#define M_CAP 4096

typedef struct {
    uint8_t data[M_CAP];
    size_t size;
} M_BUF;

static void M_Leb(M_BUF *const buf, int64_t value)
{
    bool more = true;
    while (more) {
        const uint8_t byte = value & 0x7F;
        value >>= 7;
        more =
            !((value == 0 && (byte & 0x40) == 0)
              || (value == -1 && (byte & 0x40) != 0));
        buf->data[buf->size++] = byte | (more ? 0x80 : 0);
    }
}

static void M_Raw(M_BUF *const buf, const void *const data, const size_t size)
{
    memcpy(buf->data + buf->size, data, size);
    buf->size += size;
}

static void M_Chunk(
    M_BUF *const out, const char *const id, const M_BUF *const body)
{
    M_Leb(out, (int64_t)strlen(id));
    M_Raw(out, id, strlen(id));
    M_Leb(out, (int64_t)body->size);
    M_Raw(out, body->data, body->size);
}

static void M_Vec3(
    M_BUF *const out, const char *const id, const float x, const float y,
    const float z)
{
    M_BUF body = {};
    const float v[3] = { x, y, z };
    M_Raw(&body, v, sizeof(v));
    M_Chunk(out, id, &body);
}

static void M_Box(
    M_BUF *const out, const char *const id, const float min[3],
    const float max[3])
{
    M_BUF body = {};
    M_Vec3(&body, "W2BBMin", min[0], min[1], min[2]);
    M_Vec3(&body, "W2BBMax", max[0], max[1], max[2]);
    M_Chunk(out, id, &body);
}

static void M_Sprite(
    M_BUF *const out, const int32_t index, const int32_t width,
    const int32_t height, const uint8_t colour)
{
    M_BUF body = {};
    M_Leb(&body, width);
    M_Leb(&body, height);
    M_BUF index_body = {};
    M_Leb(&index_body, index);
    M_Chunk(&body, "W2Index", &index_body);
    M_BUF pixels = {};
    for (int32_t i = 0; i < width * height; i++) {
        const uint8_t bgra[4] = { colour, colour, colour, 255 };
        M_Raw(&pixels, bgra, 4);
    }
    M_Chunk(&body, "W2TxtData", &pixels);
    M_BUF sides = {};
    const int32_t values[4] = { -16 - index, -32, 16, 8 };
    M_Raw(&sides, values, sizeof(values));
    M_Chunk(&body, "W2SprSides", &sides);
    M_Chunk(out, "W2Spr", &body);
}

static void M_Sequence(
    M_BUF *const out, const int32_t id, const int32_t *const sprites,
    const int32_t count)
{
    M_BUF body = {};
    M_Leb(&body, id);
    for (int32_t i = 0; i < count; i++) {
        M_BUF ptr = {};
        M_Leb(&ptr, sprites[i]);
        M_Chunk(&body, "W2SpritePtr", &ptr);
    }
    M_Chunk(out, "W2SpriteSeq", &body);
}

static void M_Wad(M_BUF *const wad, const int32_t version)
{
    memcpy(wad->data, "WAD2\0\0\0\0", 8);
    wad->size = 8;
    M_BUF game = {};
    M_Leb(&game, version);
    M_Chunk(wad, "W2SuggestedGameVersion", &game);

    M_BUF sprites = {};
    M_Sprite(&sprites, 0, 3, 2, 10);
    M_Sprite(&sprites, 1, 3, 2, 10);
    M_Sprite(&sprites, 2, 5, 4, 20);
    M_Chunk(wad, "W2Sprites", &sprites);

    M_BUF sequences = {};
    const int32_t first[] = { 0, 1, 2 };
    const int32_t second[] = { 2 };
    M_Sequence(&sequences, 190, first, 3);
    M_Sequence(&sequences, 7, second, 1);
    M_Chunk(wad, "W2SpriteSequences", &sequences);

    M_BUF statics = {};
    for (int32_t i = 0; i < 2; i++) {
        M_BUF st = {};
        M_Leb(&st, 30 + i);
        M_Leb(&st, 0);
        M_BUF mesh = {};
        M_BUF light = {};
        M_Leb(&light, 1);
        M_Chunk(&mesh, "W2MeshLightType", &light);
        M_Chunk(&st, "W2Mesh", &mesh);
        const float min[3] = { -10, -20, -30 };
        const float max[3] = { 10, 20, 30 };
        const float zero[3] = {};
        M_Box(&st, "W2StaticVB", i == 0 ? min : zero, i == 0 ? max : zero);
        M_Box(&st, "W2StaticCB", i == 0 ? zero : min, i == 0 ? zero : max);
        M_Chunk(&statics, "W2Static2", &st);
    }
    M_Chunk(wad, "W2Statics", &statics);
}

static const INJECT_WAD2_BLOCK *M_Find(
    const INJECT_WAD2_BLOCK *const blocks, const int32_t count,
    const int32_t block_type)
{
    for (int32_t i = 0; i < count; i++) {
        if (blocks[i].block_type == block_type) {
            return &blocks[i];
        }
    }
    return nullptr;
}

TEST(reads_the_sprites_of_a_vanilla_file)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(
        IS_OK(Wad2_Expand(wad->data, wad->size, nullptr, 0, &blocks, &count)));
    const INJECT_WAD2_BLOCK *const textures = M_Find(blocks, count, 3);
    const INJECT_WAD2_BLOCK *const seqs = M_Find(blocks, count, 4);
    CHECK(textures != nullptr && seqs != nullptr);
    if (textures != nullptr && seqs != nullptr) {
        // One sprite texture for each sprite of each sequence.
        CHECK_EQ_INT(textures->count, 4);
        CHECK_EQ_INT(seqs->count, 2);
        int32_t kind;
        int32_t id;
        int16_t length;
        uint16_t start;
        memcpy(&kind, seqs->data, 4);
        memcpy(&id, seqs->data + 4, 4);
        memcpy(&length, seqs->data + 8, 2);
        memcpy(&start, seqs->data + 10, 2);
        CHECK_EQ_INT(kind, 0);
        CHECK_EQ_INT(id, 190);
        CHECK_EQ_INT(length, -3);
        CHECK_EQ_INT(start, 0);

        // The larger image is packed first, equal images share their place,
        // and a record states the size of its image and the sides it was
        // given.
        uint16_t width;
        uint16_t height;
        int16_t sides[4];
        memcpy(&width, textures->data + 4, 2);
        memcpy(&height, textures->data + 6, 2);
        memcpy(sides, textures->data + 8, 8);
        CHECK_EQ_INT(width, 2 * 256 + 255);
        CHECK_EQ_INT(height, 1 * 256 + 255);
        CHECK_EQ_INT(sides[0], -16);
        CHECK_EQ_INT(sides[1], -32);
        CHECK_EQ_INT(sides[2], 16);
        CHECK_EQ_INT(sides[3], 8);
        CHECK(memcmp(textures->data, textures->data + 16, 4) == 0);
        int16_t second_sides[4];
        memcpy(second_sides, textures->data + 16 + 8, 8);
        CHECK_EQ_INT(second_sides[0], -17);
        CHECK(memcmp(textures->data + 4, textures->data + 16 + 4, 4) == 0);
        CHECK(memcmp(textures->data, textures->data + 2 * 16, 4) != 0);
    }
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

TEST(reads_only_the_sprite_sequences_that_are_named)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_SPRITE_SEQUENCE_2D, .slot = 7, .target = 2 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count)));
    const INJECT_WAD2_BLOCK *const textures = M_Find(blocks, count, 3);
    const INJECT_WAD2_BLOCK *const seqs = M_Find(blocks, count, 4);
    CHECK(textures != nullptr && seqs != nullptr);
    if (textures != nullptr && seqs != nullptr) {
        CHECK_EQ_INT(textures->count, 1);
        CHECK_EQ_INT(seqs->count, 1);
        int32_t kind;
        int32_t id;
        memcpy(&kind, seqs->data, 4);
        memcpy(&id, seqs->data + 4, 4);
        CHECK_EQ_INT(kind, 1);
        CHECK_EQ_INT(id, 2);
    }
    CHECK(M_Find(blocks, count, 29) == nullptr);
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

TEST(derives_the_boxes_and_flags_of_a_static)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_STATIC, .slot = 30, .target = 9 },
        { .kind = INJECT_WAD2_STATIC, .slot = 31, .target = 31 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 2, &blocks, &count)));
    const INJECT_WAD2_BLOCK *const statics = M_Find(blocks, count, 29);
    CHECK(statics != nullptr);
    if (statics != nullptr) {
        CHECK_EQ_INT(statics->count, 2);
        // id u32, mesh u16, visibility box, collision box, flags u16.
        const size_t size = 4 + 2 + 12 + 12 + 2;
        CHECK_EQ_INT(statics->size, 2 * size);
        for (int32_t i = 0; i < 2; i++) {
            const uint8_t *const r = statics->data + i * size;
            uint32_t id;
            int16_t boxes[12];
            uint16_t flags;
            memcpy(&id, r, 4);
            memcpy(boxes, r + 6, 24);
            memcpy(&flags, r + 30, 2);
            CHECK_EQ_INT(id, i == 0 ? 9 : 31);
            const int16_t want[6] = { -10, 10, 20, -20, -30, 30 };
            // The first static has only a visibility box and so no
            // collision; the second collides but cannot be seen.
            CHECK(memcmp(boxes + (i == 0 ? 0 : 6), want, 12) == 0);
            CHECK_EQ_INT(flags, i == 0 ? 1 | 2 : 0);
        }
    }
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

TEST(keeps_the_flags_and_pixel_sizes_of_a_later_game)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 14);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_STATIC, .slot = 30, .target = 30 },
        { .kind = INJECT_WAD2_SPRITE_SEQUENCE, .slot = 7, .target = 7 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 2, &blocks, &count)));
    const INJECT_WAD2_BLOCK *const statics = M_Find(blocks, count, 29);
    const INJECT_WAD2_BLOCK *const textures = M_Find(blocks, count, 3);
    CHECK(statics != nullptr && textures != nullptr);
    if (statics != nullptr && textures != nullptr) {
        uint16_t flags;
        uint16_t width;
        memcpy(&flags, statics->data + 30, 2);
        memcpy(&width, textures->data + 4, 2);
        CHECK_EQ_INT(flags, 0);
        CHECK_EQ_INT(width, 4 * 256);
    }
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

static void M_AddMoveable(
    M_BUF *const wad, const int32_t id, const double radius)
{
    M_BUF mesh = {};
    M_BUF light = {};
    M_Leb(&light, 1);
    M_Chunk(&mesh, "W2MeshLightType", &light);
    M_BUF sphere = {};
    M_Vec3(&sphere, "W2SphC", 0, 0, 0);
    M_BUF size = {};
    M_Raw(&size, &radius, sizeof(radius));
    M_Chunk(&sphere, "W2SphR", &size);
    M_Chunk(&mesh, "W2MeshSphere", &sphere);
    M_BUF moveable = {};
    M_Leb(&moveable, id);
    M_Chunk(&moveable, "W2Mesh", &mesh);
    M_BUF moveables = {};
    M_Chunk(&moveables, "W2Moveable", &moveable);
    M_Chunk(wad, "W2Moveables", &moveables);
}

TEST(uses_the_first_frame_for_a_moveable_that_has_no_animations)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_AddMoveable(wad, 72, 726.0);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_MOVEABLE, .slot = 72, .target = 72 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count)));
    const INJECT_WAD2_BLOCK *const objects = M_Find(blocks, count, 13);
    CHECK(objects != nullptr);
    if (objects != nullptr) {
        CHECK_EQ_INT(objects->count, 1);
        uint32_t frame_offset;
        uint16_t animation;
        memcpy(&frame_offset, objects->data + 16, 4);
        memcpy(&animation, objects->data + 20, 2);
        // An object with meshes and no animations is drawn with the first
        // frame of the file.
        CHECK_EQ_INT(frame_offset, 0);
        CHECK_EQ_INT(animation, 0xFFFF);
    }
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

TEST(keeps_the_level_frames_of_an_inserted_moveable_that_has_no_animations)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_AddMoveable(wad, 72, 726.0);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_MOVEABLE,
          .slot = 72,
          .target = 72,
          .insert = true },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count)));
    const INJECT_WAD2_BLOCK *const objects = M_Find(blocks, count, 13);
    CHECK(objects != nullptr);
    if (objects != nullptr) {
        uint32_t frame_offset;
        uint16_t animation;
        memcpy(&frame_offset, objects->data + 16, 4);
        memcpy(&animation, objects->data + 20, 2);
        CHECK_EQ_INT(frame_offset, 0xFFFFFFFF);
        CHECK_EQ_INT(animation, 0xFFFF);
    }
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

TEST(reads_a_mesh_that_has_no_vertices)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_BUF mesh = {};
    M_BUF sphere = {};
    M_Vec3(&sphere, "W2SphC", 0, 0, 0);
    M_Chunk(&mesh, "W2MeshSphere", &sphere);
    M_BUF moveable = {};
    M_Leb(&moveable, 72);
    M_Chunk(&moveable, "W2Mesh", &mesh);
    M_BUF moveables = {};
    M_Chunk(&moveables, "W2Moveable", &moveable);
    M_Chunk(wad, "W2Moveables", &moveables);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_MOVEABLE, .slot = 72, .target = 72 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count)));
    const INJECT_WAD2_BLOCK *const objects = M_Find(blocks, count, 13);
    CHECK(objects != nullptr);
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

TEST(names_a_moveable_by_symbol_when_the_slot_is_a_symbol)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_AddMoveable(wad, 191, 726.0);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_MOVEABLE,
          .slot = 191,
          .target = 191,
          .symbol = true },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count)));
    const INJECT_WAD2_BLOCK *const objects = M_Find(blocks, count, 13);
    CHECK(objects != nullptr);
    if (objects != nullptr) {
        uint32_t kind;
        uint32_t id;
        memcpy(&kind, objects->data, 4);
        memcpy(&id, objects->data + 4, 4);
        CHECK_EQ_INT(kind, 3);
        CHECK_EQ_INT(id, 191);
    }
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

TEST(keeps_a_mesh_radius_above_the_range_of_a_coordinate)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_AddMoveable(wad, 72, 66262.0);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_MOVEABLE, .slot = 72, .target = 72 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count)));
    const INJECT_WAD2_BLOCK *const meshes = M_Find(blocks, count, 5);
    CHECK(meshes != nullptr);
    if (meshes != nullptr) {
        uint32_t radius;
        memcpy(&radius, meshes->data + 6, 4);
        CHECK_EQ_INT(radius, 66262);
    }
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

static void M_AddTexture(M_BUF *const wad)
{
    M_BUF texture = {};
    M_Leb(&texture, 8);
    M_Leb(&texture, 8);
    M_BUF index = {};
    M_Leb(&index, 0);
    M_Chunk(&texture, "W2Index", &index);
    M_BUF pixels = {};
    memset(pixels.data, 0xFF, 8 * 8 * 4);
    pixels.size = 8 * 8 * 4;
    M_Chunk(&texture, "W2TxtData", &pixels);
    M_BUF textures = {};
    M_Chunk(&textures, "W2Txt", &texture);
    M_Chunk(wad, "W2Textures", &textures);
}

static void M_AddFrame(
    M_BUF *const frames, const float u, const float v, const bool damaged)
{
    M_BUF frame = {};
    M_Leb(&frame, 0);
    const float uv[8] = { u, v, u + 4, v, u + 4, v + 4, u, v + 4 };
    M_Raw(&frame, uv, damaged ? 12 : sizeof(uv));
    if (!damaged) {
        M_Leb(&frame, 1);
    }
    M_Chunk(frames, "W2Frame", &frame);
}

static void M_AddAnimatedTextures(M_BUF *const wad, const bool damaged)
{
    M_BUF frames = {};
    M_AddFrame(&frames, 0, 0, false);
    M_AddFrame(&frames, 4, 0, damaged);
    M_AddFrame(&frames, 0, 4, false);
    M_BUF set = {};
    M_Chunk(&set, "W2Frames", &frames);
    M_BUF sets = {};
    M_Chunk(&sets, "W2AnimatedTextureSet", &set);
    M_Chunk(wad, "W2AnimatedTextureSets", &sets);
}

static void M_AddTriangle(
    M_BUF *const wad, const float u, const float v, const int32_t last_vertex,
    const int32_t normal_count)
{
    M_BUF mesh = {};
    M_BUF light = {};
    M_Leb(&light, 1);
    M_Chunk(&mesh, "W2MeshLightType", &light);
    M_BUF positions = {};
    M_BUF shades = {};
    for (int32_t i = 0; i < 3; i++) {
        M_Vec3(&positions, "W2VxPos", (float)i, 0, 0);
        const int16_t shade = 0;
        M_BUF body = {};
        M_Raw(&body, &shade, sizeof(shade));
        M_Chunk(&shades, "W2VxShd", &body);
    }
    M_Chunk(&mesh, "W2VrtPos", &positions);
    M_Chunk(&mesh, "W2VrtShd", &shades);
    if (normal_count > 0) {
        M_BUF normals = {};
        for (int32_t i = 0; i < normal_count; i++) {
            M_Vec3(&normals, "W2VxNorm", 0, 1, 0);
        }
        M_Chunk(&mesh, "W2VrtNorm", &normals);
    }
    M_BUF poly = {};
    M_Leb(&poly, 0);
    M_Leb(&poly, 1);
    M_Leb(&poly, last_vertex);
    M_Leb(&poly, 0);
    M_Leb(&poly, 0);
    const float uv[10] = { 0, 0, 0, 0, u, v, u + 4, v, u + 4, v + 4 };
    M_Raw(&poly, uv, 4 * 4);
    M_Raw(&poly, uv + 4, 6 * 4);
    M_Leb(&poly, 0);
    M_BUF polys = {};
    M_Chunk(&polys, "W2Tr2", &poly);
    M_Chunk(&mesh, "W2Polys", &polys);
    M_BUF moveable = {};
    M_Leb(&moveable, 72);
    M_Chunk(&moveable, "W2Mesh", &mesh);
    M_BUF moveables = {};
    M_Chunk(&moveables, "W2Moveable", &moveable);
    M_Chunk(wad, "W2Moveables", &moveables);
}

TEST(plays_the_frames_of_an_animated_texture_set_on_the_polygon_that_uses_one)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_AddTexture(wad);
    M_AddAnimatedTextures(wad, false);
    M_AddTriangle(wad, 4, 0, 2, 0);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_MOVEABLE, .slot = 72, .target = 72 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count)));
    const INJECT_WAD2_BLOCK *const textures = M_Find(blocks, count, 2);
    CHECK(textures != nullptr);
    CHECK(textures->count == 3);
    const INJECT_WAD2_BLOCK *const ranges = M_Find(blocks, count, 42);
    CHECK(ranges != nullptr);
    CHECK(ranges->count == 1);
    CHECK(ranges->size == 4 + 3 * 2);
    int32_t length;
    memcpy(&length, ranges->data, sizeof(length));
    CHECK(length == 3);
    uint16_t texture_ids[3];
    memcpy(texture_ids, ranges->data + 4, sizeof(texture_ids));
    CHECK(texture_ids[0] == 0 && texture_ids[1] == 1 && texture_ids[2] == 2);
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

TEST(leaves_out_an_animated_texture_set_that_no_polygon_uses)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_AddTexture(wad);
    M_AddAnimatedTextures(wad, false);
    M_AddTriangle(wad, 2, 2, 2, 0);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_MOVEABLE, .slot = 72, .target = 72 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count)));
    CHECK(M_Find(blocks, count, 42) == nullptr);
    const INJECT_WAD2_BLOCK *const textures = M_Find(blocks, count, 2);
    CHECK(textures != nullptr);
    CHECK(textures->count == 1);
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}

TEST(reports_an_animated_texture_frame_that_is_cut_short)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_AddTexture(wad);
    M_AddAnimatedTextures(wad, true);
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    const RESULT result =
        Wad2_Expand(wad->data, wad->size, nullptr, 0, &blocks, &count);
    CHECK(!IS_OK(result));
    CHECK(result.msg != nullptr);
    CHECK(!Result_Absorb(result));
    Memory_Free(wad);
}

TEST(reports_a_polygon_that_uses_a_missing_vertex)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_AddTexture(wad);
    M_AddTriangle(wad, 0, 0, 3, 0);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_MOVEABLE, .slot = 72, .target = 72 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    const RESULT result =
        Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count);
    CHECK(!IS_OK(result));
    CHECK(result.msg != nullptr);
    CHECK(!Result_Absorb(result));
    Memory_Free(wad);
}

TEST(reports_a_mesh_with_fewer_normals_than_vertices)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_AddTexture(wad);
    M_AddTriangle(wad, 0, 0, 2, 2);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_MOVEABLE, .slot = 72, .target = 72 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    const RESULT result =
        Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count);
    CHECK(!IS_OK(result));
    CHECK(result.msg != nullptr);
    CHECK(!Result_Absorb(result));
    Memory_Free(wad);
}

TEST(reads_a_mesh_with_a_normal_for_each_vertex)
{
    M_BUF *const wad = Memory_Alloc(sizeof(M_BUF));
    M_Wad(wad, 11);
    M_AddTexture(wad);
    M_AddTriangle(wad, 0, 0, 2, 3);
    const INJECT_WAD2_SLOT slots[] = {
        { .kind = INJECT_WAD2_MOVEABLE, .slot = 72, .target = 72 },
    };
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Wad2_Expand(wad->data, wad->size, slots, 1, &blocks, &count)));
    Wad2_FreeBlocks(blocks, count);
    Memory_Free(wad);
}
