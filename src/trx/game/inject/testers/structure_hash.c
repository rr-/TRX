#include <trx/core/file.h>
#include <trx/game/inject.h>
#include <trx/game/level/identity.h>

static bool M_TestStructureHash(
    const INJECTION_CONTEXT *const ctx, const INJECTION *const injection)
{
    const uint64_t hash = Level_Identity_GetHash();
    const uint32_t count = File_ReadU32(injection->fp);
    bool found = false;
    for (uint32_t i = 0; i < count; i++) {
        const uint64_t low = File_ReadU32(injection->fp);
        const uint64_t high = File_ReadU32(injection->fp);
        found |= ((high << 32) | low) == hash;
    }
    return found;
}

REGISTER_INJECT_TESTER(ITT_STRUCTURE_HASH, M_TestStructureHash)
