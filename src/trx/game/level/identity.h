#pragma once

#include <stdint.h>

// Hashes the structure of the level that was just read from its file: the
// number of rooms, the position and size of each room, and the number of items
// the level file holds. Call it after the level file is read and before any
// injection or mod changes the level. The result stays available through
// Level_Identity_GetHash until the next call.
void Level_Identity_Compute(void);

uint64_t Level_Identity_GetHash(void);
