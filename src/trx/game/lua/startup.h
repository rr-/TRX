#pragma once

#include <trx/core/result.h>

#include <stdint.h>

// Runs the loose scripts of lua/startup in name order, then the init.lua of
// each subdirectory. The folder is merged over every layer, so a layer adds
// scripts to it, and one that has a script of the same name replaces it. Then
// runs the same scripts of each mod that is switched on, in the order the
// mods mount, from the mod alone and with the Mod object as the one argument,
// so that two mods can hold a script of the same name. A mod's script does
// not run a second time from the merged folder. A failed script of the game
// tree stops the rest and reports failure. A failed script of a mod logs an
// error and stops only the rest of that mod; the other mods' scripts and the
// startup_end event still run.
RESULT LUA_RunStartupScripts(void);

// Returns the directory of the running script, or null for a loose script. The
// string remains valid until the script returns.
const char *LUA_GetStartupScriptDir(void);

// Returns the index of the mod that holds the running script, or NO_MOD for a
// script of the game tree.
int32_t LUA_GetStartupScriptMod(void);
