#pragma once

// Reads files from a zip archive held in memory. Entries are stored or
// deflated; other methods, encryption and Zip64 are not supported.

#include <trx/core/result.h>

#include <stddef.h>
#include <stdint.h>

typedef struct ZIP ZIP;

// Reads an archive held in memory. The archive takes ownership of data, which
// Memory_Alloc made, and frees it on close, also on failure.
RESULT Zip_OpenMemory(char *data, size_t size, ZIP **out_zip);

void Zip_Close(ZIP *zip);

bool Zip_Exists(const ZIP *zip, const char *name);

// Reads an entry into a new buffer the caller frees.
RESULT Zip_Read(
    const ZIP *zip, const char *name, char **out_data, size_t *out_size);

// Calls visit with the name, size and modification time of each entry.
void Zip_Visit(
    const ZIP *zip,
    void (*visit)(void *user, const char *name, uint32_t size, uint32_t time),
    void *user);
