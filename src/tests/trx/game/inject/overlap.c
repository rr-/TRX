#include <harness/harness.h>

#include <trx/game/inject/overlap.h>

#define M_MAX_OWNERS 3

static INJECT_CLAIM M_Claim(
    const INJECT_CLAIM_TYPE type, const int32_t owner, const int32_t a,
    const int32_t b, const int32_t c)
{
    return (INJECT_CLAIM) { .type = type, .owner = owner, .key = { a, b, c } };
}

static INJECT_CLAIM M_Texture(
    const int32_t owner, const int32_t x, const int32_t y, const int32_t size)
{
    return (INJECT_CLAIM) {
        .type = INJECT_CLAIM_TEXTURE,
        .owner = owner,
        .key = { 1, x, y, size, size },
    };
}

static int32_t M_Find(
    INJECT_CLAIM *const claims, const int32_t count, const bool *const ordered,
    INJECT_OVERLAP *const out)
{
    const bool unordered[M_MAX_OWNERS * M_MAX_OWNERS] = {};
    return Inject_FindOverlaps(
        claims, count, ordered != nullptr ? ordered : unordered, M_MAX_OWNERS,
        out, 4);
}

TEST(reports_two_mods_that_replace_one_slot)
{
    INJECT_CLAIM claims[] = {
        M_Claim(INJECT_CLAIM_SLOT, 1, INJECT_SLOT_OBJECT, 7, 0),
        M_Claim(INJECT_CLAIM_SLOT, 0, INJECT_SLOT_OBJECT, 7, 0),
        M_Claim(INJECT_CLAIM_SLOT, 0, INJECT_SLOT_OBJECT, 7, 0),
        M_Claim(INJECT_CLAIM_SLOT, 2, INJECT_SLOT_STATIC_3D, 7, 0),
    };
    INJECT_OVERLAP out[4];
    CHECK_EQ_INT(M_Find(claims, 4, nullptr, out), 1);
    CHECK_EQ_INT(out[0].first.owner, 0);
    CHECK_EQ_INT(out[0].second.owner, 1);
    CHECK_EQ_INT(out[0].first.key[1], 7);
}

TEST(ignores_a_mod_that_requires_the_other)
{
    INJECT_CLAIM claims[] = {
        M_Claim(INJECT_CLAIM_ITEM, 0, 5, 0, 0),
        M_Claim(INJECT_CLAIM_ITEM, 1, 5, 0, 0),
        M_Claim(INJECT_CLAIM_ANIM_COMMANDS, 0, 3, 2, 0),
        M_Claim(INJECT_CLAIM_ANIM_COMMANDS, 1, 3, 2, 0),
    };
    bool ordered[M_MAX_OWNERS * M_MAX_OWNERS] = {};
    ordered[1 * M_MAX_OWNERS + 0] = true;
    INJECT_OVERLAP out[4];
    CHECK_EQ_INT(M_Find(claims, 4, ordered, out), 0);
}

TEST(ignores_different_edits_of_one_item)
{
    INJECT_CLAIM claims[] = {
        M_Claim(INJECT_CLAIM_ITEM, 0, 5, 0, 0),
        M_Claim(INJECT_CLAIM_ITEM, 1, 5, 1, 0),
    };
    INJECT_OVERLAP out[4];
    CHECK_EQ_INT(M_Find(claims, 2, nullptr, out), 0);
}

TEST(reports_a_new_room_index_in_a_room_that_another_mod_grew)
{
    INJECT_CLAIM claims[] = {
        M_Claim(INJECT_CLAIM_ROOM_GROWTH, 0, 4, INJECT_ROOM_PART_VERTICES, 10),
        M_Claim(INJECT_CLAIM_ROOM_GROWTH, 0, 4, INJECT_ROOM_PART_VERTICES, 11),
        M_Claim(INJECT_CLAIM_ROOM_INDEX, 0, 4, INJECT_ROOM_PART_VERTICES, 11),
        M_Claim(INJECT_CLAIM_ROOM_GROWTH, 1, 4, INJECT_ROOM_PART_VERTICES, 12),
        M_Claim(INJECT_CLAIM_ROOM_INDEX, 1, 4, INJECT_ROOM_PART_VERTICES, 12),
        M_Claim(INJECT_CLAIM_ROOM_INDEX, 1, 4, INJECT_ROOM_PART_VERTICES, 13),
        M_Claim(INJECT_CLAIM_ROOM_INDEX, 2, 4, INJECT_ROOM_PART_VERTICES, 9),
    };
    INJECT_OVERLAP out[4];
    CHECK_EQ_INT(M_Find(claims, 7, nullptr, out), 2);
    CHECK_EQ_INT(out[0].first.owner, 0);
    CHECK_EQ_INT(out[0].first.key[2], 11);
    CHECK_EQ_INT(out[0].second.owner, 1);
    CHECK_EQ_INT(out[1].first.owner, 1);
    CHECK_EQ_INT(out[1].first.key[2], 12);
    CHECK_EQ_INT(out[1].second.owner, 0);
}

TEST(ignores_a_room_part_that_the_other_mod_did_not_grow)
{
    INJECT_CLAIM claims[] = {
        M_Claim(INJECT_CLAIM_ROOM_GROWTH, 0, 4, INJECT_ROOM_PART_QUADS, 10),
        M_Claim(INJECT_CLAIM_ROOM_INDEX, 0, 4, INJECT_ROOM_PART_QUADS, 10),
        M_Claim(INJECT_CLAIM_ROOM_GROWTH, 1, 4, INJECT_ROOM_PART_TRIANGLES, 3),
        M_Claim(INJECT_CLAIM_ROOM_GROWTH, 1, 5, INJECT_ROOM_PART_QUADS, 10),
    };
    INJECT_OVERLAP out[4];
    CHECK_EQ_INT(M_Find(claims, 4, nullptr, out), 0);
}

TEST(reports_texture_rectangles_that_share_a_pixel)
{
    INJECT_CLAIM claims[] = {
        M_Texture(0, 0, 0, 8),  M_Texture(0, 8, 8, 8), M_Texture(1, 7, 7, 2),
        M_Texture(2, 16, 0, 8), M_Texture(1, 0, 8, 8),
    };
    INJECT_OVERLAP out[4];
    CHECK_EQ_INT(M_Find(claims, 5, nullptr, out), 1);
    CHECK_EQ_INT(out[0].first.owner, 0);
    CHECK_EQ_INT(out[0].second.owner, 1);
}
