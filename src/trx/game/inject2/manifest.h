#pragma once

// Reads the mod.txt of a mod. Each line holds one call, such as
// create_item(atlantean_ground, name=mummy, room=25, x=1, y=2, z=3). An
// argument is positional or key=value, and positional arguments come first. A
// value is a "string", an integer in decimal or 0x hex, or a bare name made of
// letters, digits and any of "_:.". A slot is an integer or a catalog name.
// A call ends at the end of the line, but a line break inside the
// parentheses or brackets of a record continues it. A "#" starts a comment.
// include("name.txt") reads the calls of another file of the mod in place.
// level("file.phd", hash=0x...) starts a section: the calls after it apply to
// the level of that file whose structure hash is the one given. Headers that
// follow each other are alternatives for the same section. The hash is not
// zero.
// disabled("reason") turns off the section that it is in, or the whole mod
// when it comes before the first level(...). A level header without a hash is
// only for a section that has disabled(...).
// requires("id") makes the mod load after the mod of that id in a level that
// loads both.
// script("init.lua") names a Lua script of the mod that runs once at startup.
// It comes before the first level(...) of the mod or of its game section.
// game(tr1) opens a game scope: the calls after it, up to the next game(...),
// apply only in that game. The calls before the first game(...) apply in every
// game. The calls of a game scope before its first level(...) apply to every
// level of that game.
// option(key, type=bool, default=true) declares a setting of the mod, which
// takes the row that tab=, before= and after= name in the settings menu.
// when(key) turns the whole mod off while that boolean setting is off.
// unless(key) turns the whole mod off while that setting is on.
// when(key=value) and unless(key=value) test whether an enum setting holds
// that value.
// The mod loads while all of its when and unless statements hold.
// create_item, trigger, insert, append, static, sprite_sequence, sample and the
// calls that edit a level also take when= and unless=, each an option name or
// a list of names. A name can carry the value of an enum setting, as in
// key=value. Such a call applies while its own gates and the gates of the
// mod all hold.
//
// The calls that edit a level, such as floor_edit(...) and reface(...), take
// the fields of the record of the same name as arguments. A value of such a
// call is also a list [1, 2, 3] or a nested call kind(key=value). They are
// kept as a MOD_VALUE tree.

#include <trx/core/result.h>

#include <stdint.h>

#define MOD_MAX_ARGS 12

typedef enum {
    MOD_VERB_ID,
    MOD_VERB_TITLE,
    MOD_VERB_REQUIRES,
    MOD_VERB_SCRIPT,
    MOD_VERB_SHADER,
    MOD_VERB_LEVEL,
    MOD_VERB_GAME,
    MOD_VERB_DISABLED,
    MOD_VERB_OPTION,
    MOD_VERB_WHEN,
    MOD_VERB_UNLESS,
    MOD_VERB_CREATE_ITEM,
    MOD_VERB_TRIGGER,
    MOD_VERB_INSERT,
    MOD_VERB_APPEND,
    MOD_VERB_STATIC,
    MOD_VERB_SPRITE_SEQUENCE,
    MOD_VERB_SAMPLE,
    MOD_VERB_RECORD,
} MOD_VERB;

typedef enum {
    MOD_VALUE_INT,
    MOD_VALUE_STRING,
    MOD_VALUE_NAME,
    MOD_VALUE_LIST,
    MOD_VALUE_CALL,
} MOD_VALUE_TYPE;

typedef struct MOD_VALUE {
    MOD_VALUE_TYPE type;
    int64_t number;
    // The text of a string or name, and the name of a call.
    char *text;
    // The elements of a list, or the arguments of a call.
    int32_t count;
    struct MOD_VALUE *items;
    // The names of the arguments of a call; nullptr for a positional one.
    char **keys;
} MOD_VALUE;

typedef enum {
    MOD_ARG_STRING,
    MOD_ARG_INT,
    MOD_ARG_NAME,
    MOD_ARG_SLOT,
    // A name or an integer. The text holds either one as written.
    MOD_ARG_VALUE,
    // A name, or names in brackets. The text holds them one per line.
    MOD_ARG_NAMES,
    // Names in brackets, such as [a, b]. The text holds them one per line.
    MOD_ARG_LIST,
} MOD_ARG_TYPE;

typedef struct {
    bool present;
    int32_t column;
    // The text of a string or name; nullptr for an integer, including a slot
    // given as one.
    char *text;
    // Integers wider than 63 bits, such as hashes, wrap into the sign.
    int64_t number;
} MOD_ARG;

typedef struct {
    MOD_VERB verb;
    // The file that holds the call, as the mod names it: "mod.txt" or the
    // name an include() gave. The manifest owns the text.
    const char *file;
    int32_t line;
    int32_t column;
    MOD_ARG args[MOD_MAX_ARGS];
    // For MOD_VERB_RECORD: the block that holds the record, the kind of the
    // record when the block has several, and the arguments.
    const char *block;
    const char *kind;
    MOD_VALUE record;
    // The gates of the when= and unless= arguments, as Mod_Call_GetGate writes
    // them.
    int32_t gate_count;
    char **gates;
} MOD_CALL;

typedef struct {
    int32_t count;
    MOD_CALL *calls;
    int32_t file_count;
    char **files;
    // The mod names games with game(...), and none of them is the game that
    // the manifest was read for. Such a manifest has no calls.
    bool is_other_game;
} MOD_MANIFEST;

// Reads the text of a file that include() names, and returns it null
// terminated in memory from Memory_Alloc.
typedef RESULT (*MOD_READ_FN)(void *user, const char *name, char **text);

// Reads the text of a mod.txt. On failure, the message names file_name, the
// line and the column of the first error. An unknown verb or argument, a value
// of the wrong type and a missing required argument are errors. It keeps the
// calls of every game.
RESULT Mod_Manifest_Parse(
    const char *text, const char *file_name, MOD_MANIFEST *out);

// Reads a mod.txt that can include other files, which read gives. A game of 1
// to 4 keeps only the calls that apply in that game. It does not check the
// lines of other games, and does not read the files that they include. The
// game(...) calls are then not kept, and the calls that apply to every level of
// the game come before the first level header. A game of 0 keeps every call,
// game(...) calls included.
RESULT Mod_Manifest_ParseWithIncludes(
    const char *text, const char *file_name, MOD_READ_FN read, void *user,
    int32_t game, MOD_MANIFEST *out);

void Mod_Manifest_Free(MOD_MANIFEST *manifest);

// Returns the gates of a manifest as owned text, one on each line, as
// Mod_Call_GetGate writes them. Returns nullptr when the manifest has none.
char *Mod_Manifest_GetGates(const MOD_MANIFEST *manifest);

// Returns the gate of a when(...) or unless(...) call as owned text: the name
// of the option, then "=" and the value for an enum option, with a leading
// "!" for unless(...). Returns nullptr for other calls.
char *Mod_Call_GetGate(const MOD_CALL *call);

// Returns the index of the first level header, or the number of calls when
// there is none. The calls before it apply to every level.
int32_t Mod_Manifest_GetFirstLevel(const MOD_MANIFEST *manifest);

// Returns the index after the section that starts at the level header i: the
// headers that follow each other, then the calls up to the next header.
int32_t Mod_Manifest_GetSectionEnd(const MOD_MANIFEST *manifest, int32_t i);

// Returns the first disabled(...) call among the calls from..to-1, or nullptr.
const MOD_CALL *Mod_Manifest_FindDisabled(
    const MOD_MANIFEST *manifest, int32_t from, int32_t to);

typedef enum {
    MOD_SECTION_NONE,
    MOD_SECTION_APPLIES,
    MOD_SECTION_SKIPPED,
    MOD_SECTION_DISABLED,
} MOD_SECTION_MATCH;

// Returns how the sections of a manifest match the file of a level. A section
// applies when it has no disabled(...) and one of its headers names the file
// with the structure hash of the level or without a hash. When no section
// applies, the result is disabled when a section with disabled(...) names the
// file, skipped when a section names the file with another hash, and none
// otherwise. The cause is the disabled(...) call or the first header with
// another hash, and nullptr for the other results.
MOD_SECTION_MATCH Mod_Manifest_MatchLevel(
    const MOD_MANIFEST *manifest, const char *file_name, uint64_t hash,
    const MOD_CALL **cause);

// Returns the first call with a gate for which check reports a problem, and
// puts the problem in problem as owned text. check takes the name of the
// option and the value of an enum gate or nullptr, and returns nullptr when
// the gate is valid. The gates are those of when(...), unless(...) and the
// when= and unless= arguments of other calls. Returns nullptr when every gate
// is valid.
const MOD_CALL *Mod_Manifest_FindBadGate(
    const MOD_MANIFEST *manifest,
    char *(*check)(const char *name, const char *value), char **problem);

// Returns whether every gate of the text that Mod_Manifest_GetGates made holds.
// A gate holds while holds gives true for its name and value, and a gate with a
// leading "!" holds while it gives false. The value is nullptr for a boolean
// option. Text of nullptr holds.
bool Mod_Gates_AllHold(
    const char *gates, bool (*holds)(const char *name, const char *value));

// Returns base and the gates of the call as owned text, one gate on each line,
// as Mod_Manifest_GetGates writes them. Returns nullptr when neither has a
// gate.
char *Mod_Call_GetGates(const MOD_CALL *call, const char *base);

// Returns the argument of the call called name, or nullptr if the call does
// not carry it.
const MOD_ARG *Mod_Call_Get(const MOD_CALL *call, const char *name);
