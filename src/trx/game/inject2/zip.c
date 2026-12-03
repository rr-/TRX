#include <trx/game/inject2/zip.h>

#include <trx/core/memory.h>

#include <string.h>
#include <zlib.h>

#define M_EOCD_SIGNATURE 0x06054B50
#define M_CENTRAL_SIGNATURE 0x02014B50
#define M_LOCAL_SIGNATURE 0x04034B50
#define M_EOCD_SIZE 22
#define M_MAX_COMMENT 0xFFFF

typedef struct {
    char *name;
    uint16_t method;
    uint32_t time;
    uint32_t compressed_size;
    uint32_t size;
    uint32_t local_offset;
} M_ENTRY;

struct ZIP {
    char *data;
    size_t size;
    int32_t entry_count;
    M_ENTRY *entries;
};

static uint16_t M_U16(const char *const p)
{
    const uint8_t *const b = (const uint8_t *)p;
    return (uint16_t)(b[0] | (b[1] << 8));
}

static uint32_t M_U32(const char *const p)
{
    const uint8_t *const b = (const uint8_t *)p;
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16)
        | ((uint32_t)b[3] << 24);
}

static const M_ENTRY *M_Find(const ZIP *const zip, const char *const name)
{
    for (int32_t i = 0; i < zip->entry_count; i++) {
        if (strcmp(zip->entries[i].name, name) == 0) {
            return &zip->entries[i];
        }
    }
    return nullptr;
}

RESULT Zip_OpenMemory(char *const data, const size_t size, ZIP **const out_zip)
{
    *out_zip = nullptr;
    ZIP *const zip = Memory_Alloc(sizeof(ZIP));
    zip->data = data;
    zip->size = size;

    // The end of central directory record sits before an optional comment.
    const char *eocd = nullptr;
    if (zip->size >= M_EOCD_SIZE) {
        size_t lowest = zip->size > M_EOCD_SIZE + M_MAX_COMMENT
            ? zip->size - M_EOCD_SIZE - M_MAX_COMMENT
            : 0;
        for (size_t at = zip->size - M_EOCD_SIZE + 1; at-- > lowest;) {
            if (M_U32(zip->data + at) == M_EOCD_SIGNATURE) {
                eocd = zip->data + at;
                break;
            }
        }
    }
    if (eocd == nullptr) {
        Zip_Close(zip);
        return FAIL("not a zip archive");
    }

    zip->entry_count = M_U16(eocd + 10);
    const uint32_t dir_offset = M_U32(eocd + 16);
    zip->entries = Memory_Alloc(sizeof(M_ENTRY) * (zip->entry_count + 1));
    size_t at = dir_offset;
    for (int32_t i = 0; i < zip->entry_count; i++) {
        if (at + 46 > zip->size
            || M_U32(zip->data + at) != M_CENTRAL_SIGNATURE) {
            Zip_Close(zip);
            return FAIL("the directory is damaged");
        }
        const char *const h = zip->data + at;
        const uint16_t name_len = M_U16(h + 28);
        const uint16_t extra_len = M_U16(h + 30);
        const uint16_t comment_len = M_U16(h + 32);
        if (at + 46 + name_len > zip->size || (M_U16(h + 8) & 1) != 0) {
            Zip_Close(zip);
            return FAIL("an entry is encrypted");
        }
        M_ENTRY *const entry = &zip->entries[i];
        entry->method = M_U16(h + 10);
        entry->time = M_U32(h + 12);
        entry->compressed_size = M_U32(h + 20);
        entry->size = M_U32(h + 24);
        entry->local_offset = M_U32(h + 42);
        entry->name = Memory_Alloc(name_len + 1);
        memcpy(entry->name, h + 46, name_len);
        at += 46 + name_len + extra_len + comment_len;
    }

    *out_zip = zip;
    return OK;
}

void Zip_Close(ZIP *const zip)
{
    if (zip == nullptr) {
        return;
    }
    for (int32_t i = 0; zip->entries != nullptr && i < zip->entry_count; i++) {
        Memory_FreePointer(&zip->entries[i].name);
    }
    Memory_FreePointer(&zip->entries);
    Memory_FreePointer(&zip->data);
    Memory_Free(zip);
}

bool Zip_Exists(const ZIP *const zip, const char *const name)
{
    return M_Find(zip, name) != nullptr;
}

RESULT Zip_Read(
    const ZIP *const zip, const char *const name, char **const out_data,
    size_t *const out_size)
{
    *out_data = nullptr;
    *out_size = 0;
    const M_ENTRY *const entry = M_Find(zip, name);
    if (entry == nullptr) {
        return FAIL("%s is not in the archive", name);
    }
    const size_t at = entry->local_offset;
    if (at + 30 > zip->size || M_U32(zip->data + at) != M_LOCAL_SIGNATURE) {
        return FAIL("%s has a damaged header", name);
    }
    const size_t start =
        at + 30 + M_U16(zip->data + at + 26) + M_U16(zip->data + at + 28);
    if (start + entry->compressed_size > zip->size) {
        return FAIL("%s runs past the end of the archive", name);
    }
    const char *const src = zip->data + start;

    char *const data = Memory_Alloc(entry->size + 1);
    if (entry->method == 0) {
        if (entry->compressed_size != entry->size) {
            Memory_Free(data);
            return FAIL("%s has a stored size mismatch", name);
        }
        memcpy(data, src, entry->size);
    } else if (entry->method == 8) {
        z_stream stream = {
            .next_in = (Bytef *)src,
            .avail_in = entry->compressed_size,
            .next_out = (Bytef *)data,
            .avail_out = entry->size,
        };
        if (inflateInit2(&stream, -MAX_WBITS) != Z_OK) {
            Memory_Free(data);
            return FAIL("%s cannot be inflated", name);
        }
        const int z = inflate(&stream, Z_FINISH);
        inflateEnd(&stream);
        if (z != Z_STREAM_END || stream.total_out != entry->size) {
            Memory_Free(data);
            return FAIL("%s is damaged", name);
        }
    } else {
        Memory_Free(data);
        return FAIL("%s uses compression method %d", name, entry->method);
    }
    *out_data = data;
    *out_size = entry->size;
    return OK;
}

void Zip_Visit(
    const ZIP *const zip,
    void (*const visit)(void *, const char *, uint32_t, uint32_t),
    void *const user)
{
    for (int32_t i = 0; i < zip->entry_count; i++) {
        visit(
            user, zip->entries[i].name, zip->entries[i].size,
            zip->entries[i].time);
    }
}
