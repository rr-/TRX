#pragma once

// All mods of the running game, compiled once into a pack file in the cache
// directory and held in memory. A level load takes its injection payloads
// from the pack and does not touch the disk.

#include <trx/core/vector.h>

#include <stddef.h>
#include <stdint.h>

// The prefix of an injection path that names a mod in the pack.
#define INJECT2_PATH_PREFIX "inject2:"

typedef struct {
    int32_t file_type;
    const uint8_t *data;
    size_t size;
    // The gates that turn the entry on and off, as Mod_Manifest_GetGates
    // gives them, or nullptr when it is always on.
    const char *when;
} INJECT2_ENTRY;

// Builds or reads the pack for the directories that injections are found in.
// Rebuilds it when the set of mods changed, or when a file that the compile of
// a mod read changed, since the pack was written.
void Inject2_Pack_Init(void);

void Inject2_Pack_Shutdown(void);

// Returns an owned injection path for the gameflow name, such as "caves_fd"
// or "caves_fd.bin", when a mod of that id is in the pack, or nullptr.
char *Inject2_Pack_ResolveName(const char *name);

// Returns an owned injection path that names a mod of the pack by its id. The
// mod is looked up when the injection loads.
char *Inject2_Pack_DeferName(const char *name);

typedef struct {
    char *path;
    // The ids of the mods that load before this one, one on each line, or
    // nullptr when it requires none.
    char *
        requires;
} INJECT2_LEVEL_MOD;

// Returns the reason why the mod of that id did not compile, or nullptr when it
// compiled. The pack file keeps the reasons, so they are known when the pack
// is read and not built. The text stays valid until Inject2_Pack_Shutdown.
const char *Inject2_Pack_GetFailure(const char *mod_id);

// Returns the payloads that apply to the level file the path names, by mod
// id, as a vector of INJECT2_LEVEL_MOD whose path and requires the caller
// frees, or nullptr when there are none. Call it after Inject2_Pack_Init.
VECTOR *Inject2_Pack_FindLevelMods(const char *level_path);

// Returns the ids of the mods that the mod of that id requires, one on each
// line, or nullptr when it requires none or is not in the pack. The text stays
// valid until Inject2_Pack_Shutdown.
const char *Inject2_Pack_GetRequires(const char *mod_id);

// Returns the pack entry for a path made by Inject2_Pack_Resolve, or nullptr.
// Safe to call from any thread.
const INJECT2_ENTRY *Inject2_Pack_Find(const char *path);

// Returns an owned path for an injection path from the gameflow: the mod of the
// pack that a deferred name names, or the mod folder or .zip that a path names,
// else nullptr. Call it on the main thread, after Inject2_Pack_Init.
char *Inject2_Pack_Resolve(const char *path);
