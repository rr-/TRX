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

// Returns whether the gates of a mod let it load, which holds while every gate
// holds. The gates are as Mod_Manifest_GetGates gives them: the name of a
// boolean option, which holds while the option is on, or the name of an enum
// option with "=" and a value, which holds while the option has that value.
// A leading "!" negates a gate.
bool Inject2_Mods_IsGateOpen(const char *gates);

// Checks the installed mods against the options that exist. Call it on the main
// thread before the injections of a level load.
void Inject2_Mods_Validate(void);

// Returns whether the injection path of a mod in the pack names a mod that
// loads, as of the last Inject2_Mods_Validate. A mod that names an option that
// does not exist does not load. Safe to call from any thread.
bool Inject2_Mods_IsPathLoadable(const char *path);

typedef enum {
    // The mod loads, though it may have nothing for the current level.
    INJECT2_MOD_LOADED,
    // The mod does not load. The reason holds the file, the line and the
    // error, or the error of the compiler.
    INJECT2_MOD_FAILED,
    // The mod has a section for the file of the level, and the structure hash
    // of the level is not one of its hashes: the level changed.
    INJECT2_MOD_SKIPPED,
    // The mod or the section for the level has disabled(...).
    INJECT2_MOD_DISABLED,
    // A when or an unless of the mod turns it off.
    INJECT2_MOD_OFF,
    // The mod names other games with game(...) and has nothing for this one.
    INJECT2_MOD_OTHER_GAME,
} INJECT2_MOD_STATE;

typedef struct {
    char *id;
    INJECT2_MOD_STATE state;
    char *reason;
} INJECT2_MOD_STATUS;

// Returns the status of each installed mod, in the order they were found, as
// of the last Inject2_Mods_Validate. A mod is skipped or disabled for a
// section as of the last Inject2_Mods_Apply. The array and its strings stay
// valid until the next call to it.
const INJECT2_MOD_STATUS *Inject2_Mods_GetStatuses(int32_t *count);
