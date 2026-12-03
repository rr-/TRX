#pragma once

// Mods that carry a mod.txt: a folder or a .zip in the injection directories.
// A mod runs its calls directly against the loaded level instead of going
// through the binary injection format.

#include <trx/game/game_flow/types.h>

#include <stdint.h>

// Runs the calls of every mod whose sections match the level that is loading.
// Call it once per level load, after the binary injections apply. A section
// applies when the level file name and the structure hash from
// Level_Identity_GetHash both match.
void Inject2_Mods_Apply(const GF_LEVEL *level);

// Hashes the mods that are installed: their ids, the sizes and modification
// times of their files, and the state of the options their calls depend on.
// The hash changes whenever a mod would change what a level contains.
uint64_t Inject2_Mods_GetChecksum(void);

// Registers the options that the installed mods declare with option(...),
// each holding its default and the value the settings file has for it. An
// option that already exists, built in or declared by another mod, is left as
// it is. Call it once the game's own options exist, before the settings file
// is read or after.
void Inject2_Mods_DeclareOptions(void);

// The settings row of an option that a mod declared with a tab.
typedef struct {
    char *key;
    char *tab;
    // The setting that the row sits above or below, or nullptr.
    char *before;
    char *after;
} INJECT2_OPTION_ROW;

// Returns the rows of the options that the last Inject2_Mods_DeclareOptions
// registered, in the order the mods declare them. The array stays valid until
// the next call to it.
const INJECT2_OPTION_ROW *Inject2_Mods_GetOptionRows(int32_t *count);

// Returns whether a boolean option exists and is on.
bool Inject2_Mods_IsOptionOn(const char *name);

// Returns whether the gate of a mod lets it load. The gate is the name of a
// boolean option, which lets the mod load while the option is on, or that name
// with a leading "!", which lets it load while the option is off.
bool Inject2_Mods_IsGateOpen(const char *gate);
