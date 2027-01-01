#pragma once

#include <trx/core/vector.h>

#include <stddef.h>
#include <stdint.h>

// Appends raw bytes, or a 16-bit or 32-bit value in little-endian order, to
// a byte vector. Inject_PatchLE32 overwrites four bytes that were appended
// earlier, such as a size that was not known yet. The .wad2 reader builds its
// blocks with them, and the injection loader wraps the blocks in a TRXI payload
// with them.
void Inject_PutBytes(VECTOR *buf, const void *data, size_t size);
void Inject_PutLE16(VECTOR *buf, uint16_t value);
void Inject_PutLE32(VECTOR *buf, uint32_t value);
void Inject_PatchLE32(VECTOR *buf, size_t offset, uint32_t value);
