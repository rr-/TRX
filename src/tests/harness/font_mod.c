// The font mod, far enough to reach the font's sprite textures.
//
// Reading the shipped font mod rather than a table generated alongside it
// means the tests measure text with the same metrics the game does, and that
// there is nothing to keep in step when the font changes.
//
// Layout: a folder or a zip holding mod.txt, whose sprite_sequence calls name
// the fonts in the .wad2 file beside it.
#include <harness/font_mod.h>

#include <trx/core/memory.h>
#include <trx/core/utils.h>
#include <trx/game/inject2/manifest.h>
#include <trx/game/inject2/wad2.h>
#include <trx/game/inject2/zip.h>

#include <stdio.h>
#include <string.h>

static char *M_LoadFile(const char *const path, size_t *const out_size)
{
    FILE *const fp = fopen(path, "rb");
    if (fp == nullptr) {
        return nullptr;
    }
    fseek(fp, 0, SEEK_END);
    const long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    char *const data = Memory_Alloc(size + 1);
    *out_size = fread(data, 1, size, fp);
    fclose(fp);
    return data;
}

static void M_AddSprite(FONT_MOD *const out, const SPRITE_TEXTURE sprite)
{
    out->sprites = Memory_Realloc(
        out->sprites, sizeof(SPRITE_TEXTURE) * (out->sprite_count + 1));
    out->sprites[out->sprite_count++] = sprite;
}

// A sequence's mesh index counts from the sprites the mod has appended so
// far, the way the game accumulates it while applying them.
static void M_AddSequence(
    FONT_MOD *const out, int32_t *const base, int32_t *const font_idx,
    const int32_t length, const int32_t start_index)
{
    const int32_t mesh_count = ABS(length);
    if (*font_idx < FONT_MOD_FONT_COUNT) {
        out->font_base[*font_idx] = *base + start_index;
        out->font_count[*font_idx] = mesh_count;
        (*font_idx)++;
    }
    *base += mesh_count;
}

// Reads a file of the mod from its zip, or from its folder when it has no zip.
static bool M_ReadModFile(
    ZIP *const zip, const char *const dir, const char *const rel,
    char **const data, size_t *const size)
{
    if (zip != nullptr) {
        return IS_OK(Zip_Read(zip, rel, data, size));
    }
    char path[1024];
    snprintf(path, sizeof(path), "%s/%s", dir, rel);
    *data = M_LoadFile(path, size);
    return *data != nullptr;
}

static void M_ReadWad2(
    ZIP *const zip, const char *const dir, const char *const rel,
    const INJECT2_WAD2_SLOT *const slots, const int32_t slot_count,
    FONT_MOD *const out)
{
    char *data = nullptr;
    size_t size = 0;
    INJECT2_WAD2_BLOCK *blocks = nullptr;
    int32_t count = 0;
    if (!M_ReadModFile(zip, dir, rel, &data, &size)
        || !IS_OK(Wad2_Expand(
            (const uint8_t *)data, size, slots, slot_count, &blocks, &count,
            nullptr))) {
        Memory_FreePointer(&data);
        return;
    }
    for (int32_t i = 0; i < count; i++) {
        const INJECT2_WAD2_BLOCK *const block = &blocks[i];
        if (block->chunk_type != 1) {
            continue;
        }
        if (block->block_type == 3) {
            for (uint32_t j = 0; j < block->count; j++) {
                const uint8_t *const r = block->data + j * 16;
                uint16_t atlas;
                uint16_t width;
                uint16_t height;
                int16_t sides[4];
                memcpy(&atlas, r, 2);
                memcpy(&width, r + 4, 2);
                memcpy(&height, r + 6, 2);
                memcpy(sides, r + 8, 8);
                M_AddSprite(
                    out,
                    (SPRITE_TEXTURE) {
                        .tex_page = atlas,
                        .offset = (uint16_t)(r[2] | (r[3] << 8)),
                        .width = width,
                        .height = height,
                        .x0 = sides[0],
                        .y0 = sides[1],
                        .x1 = sides[2],
                        .y1 = sides[3],
                    });
            }
        } else if (block->block_type == 4) {
            int32_t base = 0;
            int32_t font_idx = 0;
            for (uint32_t j = 0; j < block->count; j++) {
                const uint8_t *const r = block->data + j * 12;
                int16_t length;
                uint16_t start_index;
                memcpy(&length, r + 8, 2);
                memcpy(&start_index, r + 10, 2);
                M_AddSequence(out, &base, &font_idx, length, start_index);
            }
        }
    }
    Wad2_FreeBlocks(blocks, count);
    Memory_FreePointer(&data);
}

bool FontMod_Load(
    const char *const path, const int32_t game, FONT_MOD *const out)
{
    *out = (FONT_MOD) {};

    char *text = nullptr;
    size_t text_size = 0;
    ZIP *zip = nullptr;
    if (!M_ReadModFile(nullptr, path, "mod.txt", &text, &text_size)) {
        size_t zip_size = 0;
        char *const zip_data = M_LoadFile(path, &zip_size);
        if (zip_data == nullptr
            || !IS_OK(Zip_OpenMemory(zip_data, zip_size, &zip))) {
            return false;
        }
        if (!M_ReadModFile(zip, path, "mod.txt", &text, &text_size)) {
            Zip_Close(zip);
            return false;
        }
    }

    MOD_MANIFEST manifest = {};
    INJECT2_WAD2_SLOT *slots = nullptr;
    int32_t slot_count = 0;
    const char *wad = nullptr;
    if (IS_OK(Mod_Manifest_ParseWithIncludes(
            text, "mod.txt", nullptr, nullptr, game, &manifest))) {
        slots = Memory_Alloc(
            sizeof(*slots) * (size_t)(manifest.count > 0 ? manifest.count : 1));
        for (int32_t i = 0; i < manifest.count; i++) {
            const MOD_CALL *const call = &manifest.calls[i];
            if (call->verb != MOD_VERB_SPRITE_SEQUENCE) {
                continue;
            }
            const int32_t slot = (int32_t)Mod_Call_Get(call, "slot")->number;
            slots[slot_count++] = (INJECT2_WAD2_SLOT) {
                .kind = INJECT2_WAD2_SPRITE_SEQUENCE,
                .slot = slot,
                .target = slot,
            };
            wad = Mod_Call_Get(call, "file")->text;
        }
    }
    if (wad != nullptr) {
        M_ReadWad2(zip, path, wad, slots, slot_count, out);
    }

    Memory_FreePointer(&slots);
    Mod_Manifest_Free(&manifest);
    Memory_FreePointer(&text);
    if (zip != nullptr) {
        Zip_Close(zip);
    }
    return out->sprite_count > 0;
}

void FontMod_Free(FONT_MOD *const font)
{
    Memory_FreePointer(&font->sprites);
    *font = (FONT_MOD) {};
}
