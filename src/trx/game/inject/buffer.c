#include <trx/game/inject/buffer.h>

#include <string.h>

void Inject_PutBytes(
    VECTOR *const buf, const void *const data, const size_t size)
{
    if (size > 0) {
        memcpy(Vector_Expand(buf, (int32_t)size), data, size);
    }
}

void Inject_PutLE16(VECTOR *const buf, const uint16_t value)
{
    const uint8_t bytes[2] = { value & 0xFF, value >> 8 };
    Inject_PutBytes(buf, bytes, sizeof(bytes));
}

void Inject_PutLE32(VECTOR *const buf, const uint32_t value)
{
    Inject_PutLE16(buf, value & 0xFFFF);
    Inject_PutLE16(buf, value >> 16);
}

void Inject_PatchLE32(
    VECTOR *const buf, const size_t offset, const uint32_t value)
{
    uint8_t *const dst = (uint8_t *)Vector_GetData(buf) + offset;
    for (int32_t i = 0; i < 4; i++) {
        dst[i] = (value >> (8 * i)) & 0xFF;
    }
}
