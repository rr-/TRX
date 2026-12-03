#pragma once

// Reads the glyph metrics out of a shipped font mod, which is what the game
// loads them from. Only the sprite textures and the sprite sequences that name
// the two fonts are of interest; everything else in the mod is skipped.

#include <trx/game/output/types.h>

#include <stdint.h>

#define FONT_MOD_FONT_COUNT 2

typedef struct {
    SPRITE_TEXTURE *sprites;
    int32_t sprite_count;
    // Where each font's sprites start, and how many it has. The font mod
    // carries the default font first and the small font second.
    int32_t font_base[FONT_MOD_FONT_COUNT];
    int32_t font_count[FONT_MOD_FONT_COUNT];
} FONT_MOD;

// Reads the part of the mod for the game, 1 to 4. Returns false if the file is
// missing or is not a mod this can read.
bool FontMod_Load(const char *path, int32_t game, FONT_MOD *out);
void FontMod_Free(FONT_MOD *font);
