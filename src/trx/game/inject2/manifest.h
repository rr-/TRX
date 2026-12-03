#pragma once

// Reads the mod.txt of a mod. Each line holds one call, such as
// create_item(atlantean_ground, name=mummy, room=25, x=1, y=2, z=3). An
// argument is positional or key=value, and positional arguments come first. A
// value is a "string", an integer in decimal or 0x hex, or a bare name made of
// letters, digits and any of "_:.". A slot is an integer or a catalog name.
// A call ends at the end of the line, but a line break inside the
// parentheses or brackets of a record continues it. A "#" starts a comment.
// include("name.txt") reads the calls of another file of the mod in place.
// requires("id") makes the mod load after the mod of that id in a level that
// loads both.
// option(key, type=bool, default=true) declares a setting of the mod, which
// takes the row that tab=, before= and after= name in the settings menu.
// when(key) turns the whole mod on or off with a boolean setting.
// unless(key) turns the whole mod off while that setting is on.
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
    MOD_VERB_LEVEL,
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
    int32_t line;
    int32_t column;
    MOD_ARG args[MOD_MAX_ARGS];
    // For MOD_VERB_RECORD: the block that holds the record, the kind of the
    // record when the block has several, and the arguments.
    const char *block;
    const char *kind;
    MOD_VALUE record;
} MOD_CALL;

typedef struct {
    int32_t count;
    MOD_CALL *calls;
} MOD_MANIFEST;

// Reads the text of a file that include() names, and returns it null
// terminated in memory from Memory_Alloc.
typedef RESULT (*MOD_READ_FN)(void *user, const char *name, char **text);

// Reads the text of a mod.txt. On failure, the message names file_name, the
// line and the column of the first error. An unknown verb or argument, a value
// of the wrong type and a missing required argument are errors.
RESULT Mod_Manifest_Parse(
    const char *text, const char *file_name, MOD_MANIFEST *out);

// Reads a mod.txt that can include other files, which read gives.
RESULT Mod_Manifest_ParseWithIncludes(
    const char *text, const char *file_name, MOD_READ_FN read, void *user,
    MOD_MANIFEST *out);

void Mod_Manifest_Free(MOD_MANIFEST *manifest);

// Returns the argument of the call called name, or nullptr if the call does
// not carry it.
const MOD_ARG *Mod_Call_Get(const MOD_CALL *call, const char *name);
