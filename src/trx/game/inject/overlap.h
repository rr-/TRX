#pragma once
// Finds the places where two mods change the same data of a level and neither
// mod requires the other, so that the result depends on the order of their ids.

#include <stdint.h>

typedef enum {
    // key: room, part, index of the new element. The first new element of a
    // part gives the count that the level had.
    INJECT_CLAIM_ROOM_GROWTH,
    // key: room, part, index of the element that an edit uses.
    INJECT_CLAIM_ROOM_INDEX,
    // key: object, animation.
    INJECT_CLAIM_ANIM_COMMANDS,
    // key: item, kind of edit.
    INJECT_CLAIM_ITEM,
    // key: kind of slot, slot.
    INJECT_CLAIM_SLOT,
    // key: texture page, x, y, width, height.
    INJECT_CLAIM_TEXTURE,
} INJECT_CLAIM_TYPE;

typedef enum {
    INJECT_ROOM_PART_VERTICES,
    INJECT_ROOM_PART_QUADS,
    INJECT_ROOM_PART_TRIANGLES,
    INJECT_ROOM_PART_SPRITES,
    INJECT_ROOM_PART_STATICS,
} INJECT_ROOM_PART;

typedef enum {
    INJECT_SLOT_OBJECT,
    INJECT_SLOT_STATIC_3D,
    INJECT_SLOT_STATIC_2D,
} INJECT_SLOT_KIND;

typedef struct {
    INJECT_CLAIM_TYPE type;
    int32_t owner;
    int32_t key[5];
} INJECT_CLAIM;

// For INJECT_CLAIM_ROOM_INDEX, first is the claim of the edit and second the
// growth of the other mod.
typedef struct {
    INJECT_CLAIM first;
    INJECT_CLAIM second;
} INJECT_OVERLAP;

// Sorts the claims and writes up to max_out overlaps to out, one for each pair
// of owners and key. ordered[a * owner_count + b] is true when owner a loads
// after owner b because of requires. Returns the number of overlaps found,
// which can be more than max_out.
int32_t Inject_FindOverlaps(
    INJECT_CLAIM *claims, int32_t count, const bool *ordered,
    int32_t owner_count, INJECT_OVERLAP *out, int32_t max_out);
