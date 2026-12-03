#pragma once

// Compiles a mod's mod.txt and the files beside it into the record streams
// the injection appliers read: the tests, then the chunks of blocks.

#include <trx/core/result.h>

#include <stddef.h>
#include <stdint.h>

typedef struct {
    // The injection file type the mod declares, used to gate it by option.
    int32_t file_type;
    uint8_t *data;
    size_t size;
    // The file name of the level that the payload applies to, or nullptr when
    // it applies to any level.
    char *level;
    // The ids of the mods that the payload loads after, one on each line, or
    // nullptr when it requires none.
    char *
        requires;
    // The name of the boolean option that turns the payload on and off, with a
    // leading "!" when the payload is on while the option is off, or nullptr
    // when it is always on.
    char *when;
} INJECT2_PAYLOAD;

// Reads the mod at path, a folder or a .zip, into the payloads it makes: one
// for each set of calls that apply to the same level. On failure out holds
// nothing and error, when not nullptr, receives a message the caller frees.
RESULT Inject2_Compile(
    const char *path, INJECT2_PAYLOAD **out, int32_t *count, char **error);

// Returns a number that changes whenever the compiler changes: the layout
// tables and the source of the translation units of the compiler. A pack made
// by another compiler is not read.
uint64_t Inject2_Compile_GetVersion(void);

// Returns a hash of the source files of the compiler. The build generates it.
uint64_t Inject2_Compile_GetSourceHash(void);

void Inject2_FreePayloads(INJECT2_PAYLOAD *payloads, int32_t count);
