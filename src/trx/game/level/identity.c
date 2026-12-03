#include <trx/game/level/identity.h>

#include <trx/core/hash.h>
#include <trx/game/items.h>
#include <trx/game/rooms.h>

static uint64_t m_Hash = 0;

void Level_Identity_Compute(void)
{
    uint64_t hash = Hash_FNV1a64_Init();
    hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)Room_GetCount());
    for (int32_t i = 0; i < Room_GetCount(); i++) {
        const ROOM *const room = Room_Get(i);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)room->pos.x);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)room->pos.y);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)room->pos.z);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)room->size.x);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)room->size.z);
    }
    hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)Item_GetLevelCount());
    m_Hash = hash;
}

uint64_t Level_Identity_GetHash(void)
{
    return m_Hash;
}
