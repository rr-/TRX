#pragma once

// Reads the model content of a mod from a .wad2 file, the chunk format of
// Tomb Editor's WadTool, and writes the blocks that the mod's records would
// hold: texture pages, object textures, sprites, meshes, animations, objects
// and statics.
//
// The reader packs the textures that polygons use into new pages, palettizes
// them, and derives the tables that the file does not hold (object textures,
// mesh pointers, animation, frame, command and bone offsets) the way Tomb
// Editor's compiler does: statics get their flags from their boxes, and the
// images of sprites are packed into pages after the textures of the polygons.
// A texture can be smaller than a page, such as the solid image that Tomb
// Editor makes for a coloured face.
//
// Sets of animated textures that play as frames become ranges of object
// textures. A polygon whose texture area is a frame of a set, as a quad or as
// one of the four triangles of the frame and in either corner order, plays
// the set. Each frame, including each repeat of it, gets its own object
// texture, and the ranges are written as the "anim_texture_adds" block. Sets
// of other types and sets that no polygon uses are left out.

#include <trx/core/result.h>

#include <stddef.h>
#include <stdint.h>

typedef enum {
    INJECT2_WAD2_MOVEABLE,
    INJECT2_WAD2_STATIC,
    INJECT2_WAD2_SPRITE_SEQUENCE,
    INJECT2_WAD2_SPRITE_SEQUENCE_2D,
} INJECT2_WAD2_KIND;

// Names a moveable, static or sprite sequence of a .wad2 file by its id in
// the file, and the id it takes in the level. A moveable without animations
// that is inserted replaces the meshes of the object that the level has, and
// leaves a level without that object as it is.
typedef struct {
    INJECT2_WAD2_KIND kind;
    int32_t slot;
    int32_t target;
    bool insert;
    // The target is a symbol of the mod instead of a slot of the game.
    bool symbol;
} INJECT2_WAD2_SLOT;

typedef struct {
    int32_t chunk_type;
    int32_t block_type;
    uint32_t count;
    uint8_t *data;
    size_t size;
} INJECT2_WAD2_BLOCK;

// Reads a .wad2 file held in memory. When slot_count is not zero, only the
// moveables, statics and sprite sequences named in slots are read, each into
// the id that its entry gives as target. On success out_blocks holds out_count
// blocks that Wad2_FreeBlocks frees; on failure error, when not nullptr,
// receives a message the caller frees.
RESULT Wad2_Expand(
    const uint8_t *data, size_t size, const INJECT2_WAD2_SLOT *slots,
    int32_t slot_count, INJECT2_WAD2_BLOCK **out_blocks, int32_t *out_count,
    char **error);

void Wad2_FreeBlocks(INJECT2_WAD2_BLOCK *blocks, int32_t count);
