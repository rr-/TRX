#include <trx/game/inject/overlap.h>

#include <trx/core/memory.h>

#include <stdlib.h>

typedef struct {
    const bool *ordered;
    int32_t owner_count;
    INJECT_OVERLAP *out;
    int32_t max_out;
    int32_t found;
} M_STATE;

static int32_t M_GetGroup(const INJECT_CLAIM *const claim)
{
    return claim->type == INJECT_CLAIM_ROOM_INDEX ? INJECT_CLAIM_ROOM_GROWTH
                                                  : (int32_t)claim->type;
}

static int32_t M_GetRunKeys(const INJECT_CLAIM *const claim)
{
    return claim->type == INJECT_CLAIM_TEXTURE ? 1 : 2;
}

static int M_Compare(const void *const a, const void *const b)
{
    const INJECT_CLAIM *const x = a;
    const INJECT_CLAIM *const y = b;
    const int32_t group_x = M_GetGroup(x);
    const int32_t group_y = M_GetGroup(y);
    if (group_x != group_y) {
        return group_x < group_y ? -1 : 1;
    }
    for (int32_t i = 0; i < M_GetRunKeys(x); i++) {
        if (x->key[i] != y->key[i]) {
            return x->key[i] < y->key[i] ? -1 : 1;
        }
    }
    if (x->type != y->type) {
        return x->type < y->type ? -1 : 1;
    }
    if (x->owner != y->owner) {
        return x->owner < y->owner ? -1 : 1;
    }
    for (int32_t i = M_GetRunKeys(x); i < 5; i++) {
        if (x->key[i] != y->key[i]) {
            return x->key[i] < y->key[i] ? -1 : 1;
        }
    }
    return 0;
}

static bool M_IsSameRun(
    const INJECT_CLAIM *const a, const INJECT_CLAIM *const b)
{
    if (M_GetGroup(a) != M_GetGroup(b)) {
        return false;
    }
    for (int32_t i = 0; i < M_GetRunKeys(a); i++) {
        if (a->key[i] != b->key[i]) {
            return false;
        }
    }
    return true;
}

static bool M_IsUnordered(
    const M_STATE *const state, const int32_t a, const int32_t b)
{
    const int32_t n = state->owner_count;
    return a != b && !state->ordered[a * n + b] && !state->ordered[b * n + a];
}

static void M_Report(
    M_STATE *const state, const INJECT_CLAIM *const first,
    const INJECT_CLAIM *const second)
{
    if (state->found < state->max_out) {
        state->out[state->found] = (INJECT_OVERLAP) {
            .first = *first,
            .second = *second,
        };
    }
    state->found++;
}

// Reports each edit of a mod that uses an element past the count that the
// level had, in a room part that another mod grew.
static void M_CheckRoomRun(
    M_STATE *const state, const INJECT_CLAIM *const run, const int32_t count)
{
    int32_t first_new = -1;
    for (int32_t i = 0; i < count; i++) {
        if (run[i].type == INJECT_CLAIM_ROOM_GROWTH
            && (first_new < 0 || run[i].key[2] < first_new)) {
            first_new = run[i].key[2];
        }
    }
    if (first_new < 0) {
        return;
    }
    for (int32_t i = 0; i < count; i++) {
        const INJECT_CLAIM *const edit = &run[i];
        if (edit->type != INJECT_CLAIM_ROOM_INDEX || edit->key[2] < first_new
            || (i > 0 && run[i - 1].type == INJECT_CLAIM_ROOM_INDEX
                && run[i - 1].owner == edit->owner
                && run[i - 1].key[2] >= first_new)) {
            continue;
        }
        for (int32_t j = 0; j < count; j++) {
            const INJECT_CLAIM *const growth = &run[j];
            if (growth->type == INJECT_CLAIM_ROOM_GROWTH
                && (j == 0 || run[j - 1].owner != growth->owner)
                && M_IsUnordered(state, edit->owner, growth->owner)) {
                M_Report(state, edit, growth);
            }
        }
    }
}

static void M_CheckSameKeyRun(
    M_STATE *const state, const INJECT_CLAIM *const run, const int32_t count)
{
    for (int32_t i = 0; i < count; i++) {
        if (i > 0 && run[i - 1].owner == run[i].owner) {
            continue;
        }
        for (int32_t j = i + 1; j < count; j++) {
            if (run[j - 1].owner != run[j].owner
                && M_IsUnordered(state, run[i].owner, run[j].owner)) {
                M_Report(state, &run[i], &run[j]);
            }
        }
    }
}

static bool M_IsRectOverlap(
    const INJECT_CLAIM *const a, const INJECT_CLAIM *const b)
{
    return a->key[1] < b->key[1] + b->key[3]
        && b->key[1] < a->key[1] + a->key[3]
        && a->key[2] < b->key[2] + b->key[4]
        && b->key[2] < a->key[2] + a->key[4];
}

// Reports one overlap for each pair of mods whose rectangles on one texture
// page share a pixel.
static void M_CheckTextureRun(
    M_STATE *const state, const INJECT_CLAIM *const run, const int32_t count)
{
    const int32_t n = state->owner_count;
    bool *const reported = Memory_Alloc(sizeof(bool) * n * n);
    for (int32_t i = 0; i < count; i++) {
        for (int32_t j = i + 1; j < count; j++) {
            const int32_t a = run[i].owner;
            const int32_t b = run[j].owner;
            if (M_IsUnordered(state, a, b) && !reported[a * n + b]
                && M_IsRectOverlap(&run[i], &run[j])) {
                reported[a * n + b] = true;
                M_Report(state, &run[i], &run[j]);
            }
        }
    }
    Memory_Free(reported);
}

int32_t Inject_FindOverlaps(
    INJECT_CLAIM *const claims, const int32_t count, const bool *const ordered,
    const int32_t owner_count, INJECT_OVERLAP *const out, const int32_t max_out)
{
    M_STATE state = {
        .ordered = ordered,
        .owner_count = owner_count,
        .out = out,
        .max_out = max_out,
    };
    if (count == 0) {
        return 0;
    }
    qsort(claims, (size_t)count, sizeof(INJECT_CLAIM), M_Compare);
    int32_t start = 0;
    while (start < count) {
        int32_t end = start + 1;
        while (end < count && M_IsSameRun(&claims[start], &claims[end])) {
            end++;
        }
        const INJECT_CLAIM *const run = &claims[start];
        const int32_t run_count = end - start;
        bool has_owners = false;
        for (int32_t i = 1; i < run_count && !has_owners; i++) {
            has_owners = run[i].owner != run[0].owner;
        }
        if (has_owners) {
            switch (M_GetGroup(run)) {
            case INJECT_CLAIM_ROOM_GROWTH:
                M_CheckRoomRun(&state, run, run_count);
                break;
            case INJECT_CLAIM_TEXTURE:
                M_CheckTextureRun(&state, run, run_count);
                break;
            default:
                M_CheckSameKeyRun(&state, run, run_count);
                break;
            }
        }
        start = end;
    }
    return state.found;
}
