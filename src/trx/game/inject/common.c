#include <trx/game/inject/common.h>

#include <trx/config.h>
#include <trx/core/benchmark.h>
#include <trx/core/file.h>
#include <trx/core/log.h>
#include <trx/core/memory.h>
#include <trx/core/strings.h>
#include <trx/core/subsystem.h>
#include <trx/core/thread_pool.h>
#include <trx/core/utils.h>
#include <trx/core/vector.h>
#include <trx/core/vfs.h>
#include <trx/debug.h>
#include <trx/game/catalog/manager.h>
#include <trx/game/inject/buffer.h>
#include <trx/game/inject/wad2.h>
#include <trx/game/items.h>
#include <trx/game/level.h>
#include <trx/game/mods.h>
#include <trx/game/rooms.h>
#include <trx/game/savegame.h>
#include <trx/version.h>

#include <SDL2/SDL_mutex.h>
#include <stdio.h>
#include <string.h>
#include <zlib.h>

#define M_VIRTUAL_NAME "virtual_injection"
#define M_MAX_SYMBOL_NAME 256

// Names an object of a .wad2 file and the catalog key it takes in the level.
typedef struct {
    int32_t slot;
    char *key;
} M_WAD2_OBJECT;

typedef struct {
    char *path;
    // Identifies the injection in the payload cache and in the level cache:
    // the path, followed by the objects read from a .wad2 file.
    char *name;
    // Holds M_WAD2_OBJECT entries for a .wad2 file, and is nullptr for an
    // injection file.
    VECTOR *objects;
    // Gives the mod whose tree holds the path, or NO_MOD for the game tree.
    int32_t mod;
} M_DECLARED;

typedef struct {
    INJECTION *injection;
    const char *path;
    const M_DECLARED *declared;
} M_LOAD_JOB;

// Holds one injection file's decompressed payload, keyed by path.
typedef struct {
    char *path;
    char *payload;
    int32_t size;
    INJECTION_VERSION version;
    INJECTION_FILE_TYPE type;
    bool trxi;
    bool used;
} M_PAYLOAD_ENTRY;

static bool (*m_Testers[ITT_NUMBER_OF])(
    const INJECTION_CONTEXT *, const INJECTION *injection) = {};
static void (*m_Handlers[ICT_NUMBER_OF])(
    const INJECTION_CONTEXT *, INJECTION_CHUNK chunk) = {};

static INJECTION_CONTEXT m_Context = {};
static int32_t m_NumInjections = 0;
static INJECTION *m_Injections = nullptr;

// Store the injections declared by scripts for the current level.
static VECTOR *m_Declared = nullptr;
static void (*m_CollectDeclared)(void) = nullptr;

static int32_t m_DataCounts[IDT_NUMBER_OF] = {};
static int32_t m_MaxStaticObject3DId = -1;
static int32_t m_MaxStaticObject2DId = -1;
static VECTOR *m_RoomMeta = nullptr;
static LEVEL_CONTEXT_INFO m_CachedInfo = {};
static uint16_t *m_PaletteMap = nullptr;

// Caches decompressed payloads for the current level. Unused entries are
// dropped after each load.
static VECTOR *m_PayloadCache = nullptr;
static SDL_mutex *m_PayloadCacheMutex = nullptr;

// Serializes file lookups, as the virtual file system is not safe to use from
// several threads at once.
static SDL_mutex *m_VfsMutex = nullptr;
static size_t m_PaletteMapSize = 0;

static bool M_IsRelevant(
    const INJECTION_CONTEXT *const ctx, const INJECTION_FILE_TYPE type)
{
    const bool stats = (ctx->mode == INJECTION_MODE_STATS);

    if (stats) {
        switch (type) {
        case IFT_GENERAL:
        case IFT_FLOOR_DATA:
        case IFT_PS1_ENEMY:
            break;

        default:
            return false;
        }
    }

    switch (type) {
    case IFT_GENERAL:
    case IFT_LARA_ANIMS:
    case IFT_BRAID:
    case IFT_SKYBOX:
    case IFT_PS1_BLEND:
        return true;

    case IFT_FLOOR_DATA:
        return g_Config.gameplay.fix_floor_data_issues;

    case IFT_ITEM_POSITION:
        return g_Config.visuals.fix_item_rots;

    case IFT_TEXTURE_FIX:
        return g_Config.visuals.fix_texture_issues;

    case IFT_ALTER_ANIM_SPRITE:
        return g_Config.visuals.fix_animated_sprites == (g_TRVersion >= 2);

    case IFT_PS1_SFX:
        return g_Config.audio.enable_ps1_sfx;

    case IFT_PS1_ENEMY: {
        if (!g_Config.gameplay.restore_ps1_enemies) {
            return false;
        }
        const SAVEGAME_INFO *const info =
            SG_Manager_GetSavegameInfo(SG_Manager_GetBoundSlot());
        if (info != nullptr && (info->initial_version == SG_VERSION_LEGACY)) {
            return false;
        }
        return true;
    }

    default:
        return false;
    }
}

static INJECTION_CHUNK M_ReadChunk(const INJECTION *const injection)
{
    INJECTION_CHUNK chunk = {
        .injection = injection,
        .type = File_ReadS32(injection->fp),
        .version = 1,
    };
    if (injection->trxi) {
        chunk.version = File_ReadS32(injection->fp);
    }
    chunk.num_blocks = File_ReadS32(injection->fp);
    chunk.total_size = File_ReadS32(injection->fp);
    return chunk;
}

static bool M_SymbolContextToCatalog(
    const INJECTION_SYMBOL_CONTEXT context, CATALOG_CONTEXT *const out_context)
{
    switch (context) {
    case ISC_OBJECTS:
        *out_context = CATALOG_OBJECTS;
        return true;
    case ISC_MUSIC:
        *out_context = CATALOG_MUSIC;
        return true;
    case ISC_SAMPLES:
        *out_context = CATALOG_SAMPLES;
        return true;
    case ISC_LARA_STATES:
        *out_context = CATALOG_LARA_STATES;
        return true;
    case ISC_LARA_ANIMS:
        *out_context = CATALOG_LARA_ANIMS;
        return true;
    case ISC_ITEM_ACTIONS:
        *out_context = CATALOG_ITEM_ACTIONS;
        return true;
    default:
        return false;
    }
}

// Read a symbol and mint its catalog key when it does not exist.
static INJECTION_SYMBOL M_ReadSymbol(TRX_FILE *const file)
{
    INJECTION_SYMBOL symbol = { .id = NO_CATALOG_ID };
    const INJECTION_SYMBOL_CONTEXT file_context = File_ReadS32(file);
    symbol.slot = File_ReadS32(file);
    const int32_t name_length = File_ReadS32(file);

    char name[M_MAX_SYMBOL_NAME] = {};
    if (name_length <= 0 || name_length >= M_MAX_SYMBOL_NAME) {
        LOG_WARNING("symbol name length %d is out of range", name_length);
        File_Skip(file, MAX(name_length, 0) + sizeof(int32_t));
        return symbol;
    }
    File_ReadData(file, name, name_length);
    // Reserved for per-symbol flags.
    File_Skip(file, sizeof(int32_t));

    if (!M_SymbolContextToCatalog(file_context, &symbol.context)) {
        LOG_WARNING("symbol '%s' has unknown context %d", name, file_context);
        return symbol;
    }

    symbol.id = Catalog_KeyToID(symbol.context, name, NO_CATALOG_ID);
    if (symbol.id == NO_CATALOG_ID) {
        SHOULD(
            Catalog_CreateKey(symbol.context, name, &symbol.id),
            "the symbol is left out");
    }
    return symbol;
}

static void M_ReadSymbols(INJECTION *const injection, const int32_t data_count)
{
    Memory_FreePointer(&injection->symbols);
    injection->num_symbols = data_count;
    injection->symbols =
        Memory_Alloc(sizeof(INJECTION_SYMBOL) * MAX(data_count, 1));
    for (int32_t i = 0; i < data_count; i++) {
        injection->symbols[i] = M_ReadSymbol(injection->fp);
    }
}

static void M_InitialiseBlock(
    INJECTION *const injection, TRX_FILE *const file,
    const INJECTION_VERSION version)
{
    const INJECTION_DATA_TYPE data_type = File_ReadS32(file);
    const int32_t data_count = File_ReadS32(file);
    const int32_t data_size = File_ReadS32(file);

    if (injection->trxi
        && (data_type == IDT_OBJECT_MESHES || data_type == IDT_ANIM_FRAMES)) {
        // TRXI counts records; the level loader sizes these arenas in
        // legacy 16-bit words, and the native form never exceeds the
        // canonical one, so the byte size gives a safe upper bound.
        m_DataCounts[data_type] += data_size / 2;
        File_Skip(file, data_size);
        return;
    }

    if (data_type >= 0 && data_type < IDT_NUMBER_OF) {
        m_DataCounts[data_type] += data_count;
    }

    if (injection->trxi
        && (data_type == IDT_SAMPLE_INFOS
            || data_type == IDT_NAMED_SAMPLE_INFOS)) {
        for (int32_t i = 0; i < data_count; i++) {
            // Skip ID, volume and chance, then pitch and range.
            File_Skip(file, 3 * sizeof(int16_t) + 2 * sizeof(int8_t));
            File_Skip(file, sizeof(uint16_t));
            const uint8_t num_samples = File_ReadU8(file);
            m_DataCounts[IDT_SAMPLE_INDICES] += num_samples;
            for (int32_t j = 0; j < num_samples; j++) {
                const uint8_t mode = File_ReadU8(file);
                if (mode == 0) {
                    const int32_t sample_length = File_ReadS32(file);
                    m_DataCounts[IDT_SAMPLE_DATA] += sample_length;
                    File_Skip(file, sample_length);
                } else {
                    File_Skip(file, sizeof(uint32_t));
                }
            }
        }
        return;
    }

    switch (data_type) {
    case IDT_STATIC_OBJECTS: {
        for (int32_t i = 0; i < data_count; i++) {
            const int32_t static_id = File_ReadS32(file);
            if (static_id > m_MaxStaticObject3DId) {
                m_MaxStaticObject3DId = static_id;
            }
            File_Skip(file, 28);
        }
        return;
    }

    case IDT_SPRITE_SEQUENCES: {
        for (int32_t i = 0; i < data_count; i++) {
            const INJECT_OBJECT_TYPE obj_type = File_ReadS32(file);
            const int32_t obj_id = File_ReadS32(file);
            if (obj_type == OBJ_TYPE_STATIC2D
                && obj_id > m_MaxStaticObject2DId) {
                m_MaxStaticObject2DId = obj_id;
            }
            if (obj_type == OBJ_TYPE_OBJECT && version < INJ_VERSION_5) {
                File_Skip(file, 16);
            }
            File_Skip(file, sizeof(int16_t) * 2);
        }
        return;
    }

    case IDT_ROOM_EDIT_META: {
        if (m_RoomMeta == nullptr) {
            m_RoomMeta = Vector_Create(sizeof(INJECTION_ROOM_META));
        }
        for (int32_t i = 0; i < data_count; i++) {
            INJECTION_ROOM_META meta = {
                .room_index = File_ReadS16(file),
                .num_vertices = File_ReadS16(file),
                .num_quads = File_ReadS16(file),
                .num_triangles = File_ReadS16(file),
                .num_static_2ds = File_ReadS16(file),
            };
            if (version >= INJ_VERSION_3) {
                meta.num_static_3ds = File_ReadS16(file);
            }
            if (version >= INJ_VERSION_11) {
                meta.num_sectors = File_ReadS16(file);
            }
            Vector_Add(m_RoomMeta, &meta);
        }

        return;
    }

    case IDT_SYMBOLS:
        M_ReadSymbols(injection, data_count);
        return;

    case IDT_NAMED_SAMPLE_INFOS:
    case IDT_SAMPLE_INFOS: {
        for (int32_t i = 0; i < data_count; i++) {
            // Skip ID, volume and chance
            File_Skip(file, 3 * sizeof(int16_t));
            const int16_t flags = File_ReadS16(file);
            if (version >= INJ_VERSION_6) {
                // Skip range and pitch
                File_Skip(file, sizeof(int32_t) + sizeof(int8_t));
            }
            const int16_t num_samples = (flags >> 2) & 0xF;
            m_DataCounts[IDT_SAMPLE_INDICES] += num_samples;
            if (g_TRVersion == 1 || version >= INJ_VERSION_4) {
                for (int32_t j = 0; j < num_samples; j++) {
                    const int32_t sample_length = File_ReadS32(file);
                    m_DataCounts[IDT_SAMPLE_DATA] += sample_length;
                    File_Skip(file, sizeof(char) * sample_length);
                }
            } else if (g_TRVersion >= 2) {
                File_Skip(file, sizeof(uint32_t));
            }
        }

        return;
    }

    default:
        break;
    }

    File_Skip(file, data_size);
}

// Returns the cached entry for a path, or nullptr if there is none. The caller
// must hold the cache lock.
static M_PAYLOAD_ENTRY *M_GetCachedPayload(const char *const path)
{
    if (m_PayloadCache == nullptr || path == nullptr) {
        return nullptr;
    }
    for (int32_t i = 0; i < m_PayloadCache->count; i++) {
        M_PAYLOAD_ENTRY *const entry = Vector_Get(m_PayloadCache, i);
        if (strcmp(entry->path, path) == 0) {
            return entry;
        }
    }
    return nullptr;
}

static void M_StorePayload(
    const char *const path, const char *const payload, const int32_t size,
    const INJECTION_VERSION version, const INJECTION_FILE_TYPE type,
    const bool trxi)
{
    if (path == nullptr) {
        return;
    }
    SDL_LockMutex(m_PayloadCacheMutex);
    if (M_GetCachedPayload(path) == nullptr) {
        if (m_PayloadCache == nullptr) {
            m_PayloadCache = Vector_Create(sizeof(M_PAYLOAD_ENTRY));
        }
        const M_PAYLOAD_ENTRY entry = {
            .path = Memory_DupStr(path),
            .payload = Memory_Dup(payload, size),
            .size = size,
            .version = version,
            .type = type,
            .trxi = trxi,
            .used = true,
        };
        Vector_Add(m_PayloadCache, &entry);
    }
    SDL_UnlockMutex(m_PayloadCacheMutex);
}

// Sets up an injection from the cache and reports whether it was found.
static bool M_LoadFromCache(
    INJECTION *const injection, const char *const file_name)
{
    SDL_LockMutex(m_PayloadCacheMutex);
    M_PAYLOAD_ENTRY *const entry = M_GetCachedPayload(file_name);
    if (entry == nullptr) {
        SDL_UnlockMutex(m_PayloadCacheMutex);
        return false;
    }
    entry->used = true;
    injection->path = Memory_DupStr(file_name);
    injection->version = entry->version;
    injection->type = entry->type;
    injection->trxi = entry->trxi;
    injection->relevant = M_IsRelevant(&m_Context, entry->type);
    if (injection->relevant) {
        injection->fp = File_OpenBuffer(entry->payload, entry->size);
        File_SetSoftFailure(injection->fp, true);
    }
    SDL_UnlockMutex(m_PayloadCacheMutex);
    return true;
}

// Drops entries unused by this load, keeping only the current level's data.
static void M_PrunePayloadCache(void)
{
    if (m_PayloadCache == nullptr) {
        return;
    }
    for (int32_t i = m_PayloadCache->count - 1; i >= 0; i--) {
        M_PAYLOAD_ENTRY *const entry = Vector_Get(m_PayloadCache, i);
        if (entry->used) {
            entry->used = false;
            continue;
        }
        Memory_FreePointer(&entry->path);
        Memory_FreePointer(&entry->payload);
        Vector_RemoveAt(m_PayloadCache, i);
    }
}

static void M_FreePayloadCache(void)
{
    if (m_PayloadCache == nullptr) {
        return;
    }
    for (int32_t i = 0; i < m_PayloadCache->count; i++) {
        M_PAYLOAD_ENTRY *const entry = Vector_Get(m_PayloadCache, i);
        Memory_FreePointer(&entry->path);
        Memory_FreePointer(&entry->payload);
    }
    Vector_Free(m_PayloadCache);
    m_PayloadCache = nullptr;
}

static void M_ReadFile(
    INJECTION *const injection, TRX_FILE *const file,
    const char *const file_name)
{
    const char *const inj_name =
        file_name == nullptr ? M_VIRTUAL_NAME : file_name;
    char *payload = nullptr;
    injection->path = Memory_DupStr(inj_name);
    File_SetSoftFailure(file, true);

    const uint32_t magic = File_ReadU32(file);
    if (File_HasFailed(file)
        || (magic != INJECTION_MAGIC && magic != INJECTION_MAGIC_TRXI)) {
        LOG_WARNING("Invalid injection magic in %s", inj_name);
        goto cleanup;
    }

    injection->trxi = magic == INJECTION_MAGIC_TRXI;
    if (injection->trxi) {
        const int32_t format_major = File_ReadS32(file);
        if (format_major > INJECTION_TRXI_FORMAT_MAJOR) {
            LOG_WARNING(
                "%s uses format major %d, this build reads up to %d", inj_name,
                format_major, INJECTION_TRXI_FORMAT_MAJOR);
            goto cleanup;
        }
        // Layouts shared with the legacy reader sit at their newest
        // revision, so shared code takes its current paths.
        injection->version = INJ_CURRENT_VERSION;
    } else {
        injection->version = File_ReadS32(file);
        if (injection->version < INJ_VERSION_2
            || injection->version > INJ_CURRENT_VERSION) {
            LOG_WARNING(
                "%s uses unsupported version %d", inj_name, injection->version);
            goto cleanup;
        }
    }

    injection->type = File_ReadS32(file);
    if (injection->type < 0 || injection->type >= IFT_NUMBER_OF) {
        LOG_WARNING("%s is of unknown type %d", inj_name, injection->type);
        goto cleanup;
    }

    injection->relevant = M_IsRelevant(&m_Context, injection->type);
    if (!injection->relevant) {
        goto cleanup;
    }

    const int32_t uncompressed_size = File_ReadS32(file);
    const int32_t compressed_size = File_ReadS32(file);

    size_t compressed_left;
    const char *const compressed = File_PeekBytes(file, &compressed_left);
    payload = Memory_Alloc(uncompressed_size);

    uLongf uncompressed_sizef = uncompressed_size;
    const int32_t error_code = uncompress(
        (Bytef *)payload, &uncompressed_sizef, (const Bytef *)compressed,
        (uLongf)compressed_size);
    if (error_code != Z_OK) {
        LOG_WARNING("Failed to decompress injection payload (%d)", error_code);
        injection->relevant = false;
        goto cleanup;
    }

    M_StorePayload(
        file_name, payload, uncompressed_size, injection->version,
        injection->type, injection->trxi);
    injection->fp = File_OpenBuffer(payload, uncompressed_size);
    File_SetSoftFailure(injection->fp, true);
    if (m_Context.mode != INJECTION_MODE_STATS) {
        LOG_INFO("%s queued for injection", inj_name);
    }

cleanup:
    Memory_FreePointer(&payload);
    File_Close(file);
}

static void M_InitialiseInjection(INJECTION *const injection)
{
    if (!injection->relevant || injection->fp == nullptr) {
        return;
    }

    File_Seek(injection->fp, 0, FILE_SEEK_SET);

    if (injection->trxi) {
        // Tests are executed after the main level data is loaded.
        const int32_t test_count = File_ReadS32(injection->fp);
        for (int32_t i = 0; i < test_count; i++) {
            File_Skip(injection->fp, 2 * sizeof(int32_t));
            const int32_t test_size = File_ReadS32(injection->fp);
            File_Skip(injection->fp, test_size);
        }
    } else {
        // Tests are executed after the main level data is loaded.
        File_Skip(injection->fp, sizeof(int32_t));
        const int32_t test_size = File_ReadS32(injection->fp);
        File_Skip(injection->fp, test_size);
    }

    const int32_t num_chunks = File_ReadS32(injection->fp);
    for (int32_t i = 0; i < num_chunks; i++) {
        const INJECTION_CHUNK chunk = M_ReadChunk(injection);
        for (int32_t j = 0; j < chunk.num_blocks; j++) {
            M_InitialiseBlock(injection, injection->fp, injection->version);
        }
    }

    File_Seek(injection->fp, 0, FILE_SEEK_SET);
}

// Opens the bytes of an injection in memory: from the mod that declared it,
// or else from the file system by the path.
static RESULT M_OpenSource(
    const M_DECLARED *const declared, const char *const path,
    TRX_FILE **const file)
{
    SDL_LockMutex(m_VfsMutex);
    const RESULT opened = declared != nullptr && declared->mod != NO_MOD
        ? Vfs_OpenInMemoryFrom(
              GameMods_GetVfs(declared->mod), declared->path, file)
        : Vfs_OpenInMemory(path, file);
    SDL_UnlockMutex(m_VfsMutex);
    return opened;
}

// Writes a TRXI payload that holds the symbols of the objects, then the
// blocks the .wad2 reader made, grouped into chunks in the order the format
// fixes.
static VECTOR *M_BuildWad2Payload(
    const M_DECLARED *const declared, const INJECT_WAD2_BLOCK *const blocks,
    const int32_t block_count)
{
    static const INJECTION_CHUNK_TYPE chunk_order[] = {
        ICT_SYMBOLS,        ICT_TEXTURE_DATA, ICT_TEXTURE_INFO, ICT_MESH_DATA,
        ICT_ANIMATION_DATA, ICT_OBJECT_DATA,  ICT_SFX_DATA,     ICT_DATA_EDITS,
    };

    VECTOR *const out = Vector_Create(sizeof(uint8_t));
    Inject_PutLE32(out, 0);
    const size_t chunk_count_offset = out->count;
    Inject_PutLE32(out, 0);
    uint32_t chunk_count = 0;
    for (size_t i = 0; i < ARRAY_SIZE(chunk_order); i++) {
        uint32_t chunk_blocks = chunk_order[i] == ICT_SYMBOLS ? 1 : 0;
        for (int32_t j = 0; j < block_count; j++) {
            if (blocks[j].chunk_type == (int32_t)chunk_order[i]) {
                chunk_blocks++;
            }
        }
        if (chunk_blocks == 0) {
            continue;
        }

        Inject_PutLE32(out, chunk_order[i]);
        Inject_PutLE32(out, 1);
        Inject_PutLE32(out, chunk_blocks);
        const size_t chunk_size_offset = out->count;
        Inject_PutLE32(out, 0);
        const size_t chunk_start = out->count;

        if (chunk_order[i] == ICT_SYMBOLS) {
            Inject_PutLE32(out, IDT_SYMBOLS);
            Inject_PutLE32(out, (uint32_t)declared->objects->count);
            const size_t symbols_size_offset = out->count;
            Inject_PutLE32(out, 0);
            const size_t symbols_start = out->count;
            for (int32_t j = 0; j < declared->objects->count; j++) {
                const M_WAD2_OBJECT *const object =
                    Vector_Get(declared->objects, j);
                const size_t length = strlen(object->key);
                Inject_PutLE32(out, ISC_OBJECTS);
                Inject_PutLE32(out, (uint32_t)object->slot);
                Inject_PutLE32(out, (uint32_t)length);
                Inject_PutBytes(out, object->key, length);
                Inject_PutLE32(out, 0);
            }
            Inject_PatchLE32(
                out, symbols_size_offset,
                (uint32_t)(out->count - symbols_start));
        }
        for (int32_t j = 0; j < block_count; j++) {
            const INJECT_WAD2_BLOCK *const block = &blocks[j];
            if (block->chunk_type != (int32_t)chunk_order[i]) {
                continue;
            }
            Inject_PutLE32(out, (uint32_t)block->block_type);
            Inject_PutLE32(out, block->count);
            Inject_PutLE32(out, (uint32_t)block->size);
            Inject_PutBytes(out, block->data, block->size);
        }
        Inject_PatchLE32(
            out, chunk_size_offset, (uint32_t)(out->count - chunk_start));
        chunk_count++;
    }
    Inject_PatchLE32(out, chunk_count_offset, chunk_count);
    return out;
}

static void M_LoadFromWad2(
    INJECTION *const injection, const M_DECLARED *const declared)
{
    injection->path = Memory_DupStr(declared->name);
    injection->version = INJ_CURRENT_VERSION;
    injection->type = IFT_GENERAL;
    injection->trxi = true;
    injection->relevant = M_IsRelevant(&m_Context, injection->type);
    if (!injection->relevant) {
        return;
    }

    TRX_FILE *file = nullptr;
    const RESULT opened = M_OpenSource(declared, declared->path, &file);
    if (!SHOULD(opened, "the injection is left out")) {
        injection->relevant = false;
        return;
    }

    ASSERT(declared->objects->count > 0);
    INJECT_WAD2_SLOT *const slots =
        Memory_Alloc(sizeof(INJECT_WAD2_SLOT) * declared->objects->count);
    for (int32_t i = 0; i < declared->objects->count; i++) {
        const M_WAD2_OBJECT *const object = Vector_Get(declared->objects, i);
        slots[i] = (INJECT_WAD2_SLOT) {
            .kind = INJECT_WAD2_MOVEABLE,
            .slot = object->slot,
            .target = object->slot,
            .symbol = true,
        };
    }

    size_t size = 0;
    const char *const data = File_PeekBytes(file, &size);
    INJECT_WAD2_BLOCK *blocks = nullptr;
    int32_t block_count = 0;
    const RESULT read = Wad2_Expand(
        (const uint8_t *)data, size, slots, declared->objects->count, &blocks,
        &block_count);
    if (!SHOULD(
            Result_Prefix(read, "%s cannot be read", declared->path),
            "the injection is left out")) {
        injection->relevant = false;
    } else {
        VECTOR *const payload =
            M_BuildWad2Payload(declared, blocks, block_count);
        const int32_t payload_size = payload->count;
        M_StorePayload(
            declared->name, Vector_GetData(payload), payload_size,
            injection->version, injection->type, injection->trxi);
        injection->fp = File_OpenOwnedBuffer(
            Vector_Detach(payload), payload_size, declared->name);
        File_SetSoftFailure(injection->fp, true);
        if (m_Context.mode != INJECTION_MODE_STATS) {
            LOG_INFO("%s queued for injection", declared->name);
        }
    }

    Wad2_FreeBlocks(blocks, block_count);
    Memory_Free(slots);
    File_Close(file);
}

static void M_LoadFromFile(
    INJECTION *const injection, const char *const file_name,
    const M_DECLARED *const declared)
{
    if (M_LoadFromCache(injection, file_name)) {
        return;
    }
    if (declared != nullptr && declared->objects != nullptr) {
        M_LoadFromWad2(injection, declared);
        return;
    }

    TRX_FILE *file = nullptr;
    const RESULT opened = M_OpenSource(declared, file_name, &file);
    if (!SHOULD(opened, "the injection is left out")) {
        return;
    }

    M_ReadFile(injection, file, file_name);
}

static void M_LoadInjectionJob(void *const user_data)
{
    const M_LOAD_JOB *const job = user_data;
    M_LoadFromFile(job->injection, job->path, job->declared);
}

static bool M_IsApplicable(const INJECTION *const injection)
{
    const int32_t test_count = File_ReadS32(injection->fp);
    if (!injection->trxi) {
        File_Skip(injection->fp, sizeof(int32_t));
    }

    bool applicable = true;
    for (int32_t i = 0; i < test_count; i++) {
        const INJECTION_TEST_TYPE type = File_ReadS32(injection->fp);
        if (injection->trxi) {
            const int32_t version = File_ReadS32(injection->fp);
            const int32_t size = File_ReadS32(injection->fp);
            const size_t test_end = File_Pos(injection->fp) + size;
            if (type < 0 || type >= ITT_NUMBER_OF || m_Testers[type] == nullptr
                || version > 1) {
                // An unknown condition cannot be assumed to hold.
                LOG_WARNING(
                    "Unknown injection test type %d version %d", type, version);
                applicable = false;
            } else {
                applicable &= m_Testers[type](&m_Context, injection);
            }
            File_Seek(injection->fp, test_end, FILE_SEEK_SET);
        } else if (
            type < 0 || type >= ITT_NUMBER_OF || m_Testers[type] == nullptr) {
            LOG_WARNING("Unknown injection test type %d", type);
            applicable = false;
            break;
        } else {
            applicable &= m_Testers[type](&m_Context, injection);
        }
    }

    return applicable;
}

static void M_FreeObjects(VECTOR *const objects)
{
    if (objects == nullptr) {
        return;
    }
    for (int32_t i = 0; i < objects->count; i++) {
        M_WAD2_OBJECT *const object = Vector_Get(objects, i);
        Memory_FreePointer(&object->key);
    }
    Vector_Free(objects);
}

static void M_ClearDeclared(void)
{
    if (m_Declared == nullptr) {
        return;
    }
    for (int32_t i = 0; i < m_Declared->count; i++) {
        M_DECLARED *const declared = Vector_Get(m_Declared, i);
        Memory_FreePointer(&declared->path);
        Memory_FreePointer(&declared->name);
        M_FreeObjects(declared->objects);
    }
    Vector_Free(m_Declared);
    m_Declared = nullptr;
}

static const M_DECLARED *M_GetDeclared(const int32_t idx)
{
    ASSERT(m_Declared != nullptr && idx < m_Declared->count);
    return Vector_Get(m_Declared, idx);
}

// Returns the path of an injection that the level names, or the name of a
// declared injection.
static const char *M_GetInjectionPath(
    const GF_LEVEL *const level, const int32_t idx)
{
    if (idx < level->injections.count) {
        return level->injections.data_paths[idx];
    }
    return Inject_GetDeclaredName(idx - level->injections.count);
}

// Returns the declaration of an injection loaded by a level, or nullptr when
// the game flow names it.
static const M_DECLARED *M_GetInjectionDeclaration(
    const GF_LEVEL *const level, const int32_t idx)
{
    if (idx < level->injections.count) {
        return nullptr;
    }
    return M_GetDeclared(idx - level->injections.count);
}

static char *M_FindDeclaredPath(const char *const name, const char *const dir)
{
    char *own = nullptr;
    if (dir != nullptr && strpbrk(name, "/\\") == nullptr) {
        own = String_Format("%s/%s", dir, name);
        if (!Vfs_Exists(own)) {
            Memory_FreePointer(&own);
        }
    }
    if (own == nullptr && Vfs_Exists(name)) {
        own = Memory_DupStr(name);
    }
    if (own == nullptr) {
        own = String_Format("injections/%s", name);
        if (!Vfs_Exists(own)) {
            Memory_FreePointer(&own);
        }
    }
    if (own == nullptr) {
        LOG_WARNING("no injection named '%s' was found", name);
    }
    return own;
}

static char *M_FindModPath(
    const char *const name, const char *const dir, const int32_t mod)
{
    if (mod == NO_MOD) {
        return M_FindDeclaredPath(name, dir);
    }
    if (Vfs_ExistsFrom(GameMods_GetVfs(mod), name)) {
        return Memory_DupStr(name);
    }
    LOG_WARNING(
        "mod '%s' has no injection named '%s'", GameMods_GetId(mod), name);
    return nullptr;
}

// Names a declared file by its path, after the id of the mod that declares it.
static char *M_NameDeclared(const char *const path, const int32_t mod)
{
    return mod != NO_MOD ? String_Format("%s/%s", GameMods_GetId(mod), path)
                         : Memory_DupStr(path);
}

static M_DECLARED *M_AddDeclared(
    char *const path, VECTOR *const objects, const int32_t mod)
{
    if (m_Declared == nullptr) {
        m_Declared = Vector_Create(sizeof(M_DECLARED));
    }
    const M_DECLARED declared = {
        .path = path,
        .name = M_NameDeclared(path, mod),
        .objects = objects,
        .mod = mod,
    };
    Vector_Add(m_Declared, &declared);
    return Vector_Get(m_Declared, m_Declared->count - 1);
}

// Names a declared .wad2 file by its path and its objects in slot order, so
// that the name does not depend on the order of the declarations.
static void M_NameWad2(M_DECLARED *const declared)
{
    size_t size = strlen(declared->name) + 1;
    for (int32_t i = 0; i < declared->objects->count; i++) {
        const M_WAD2_OBJECT *const object = Vector_Get(declared->objects, i);
        size += snprintf(nullptr, 0, ":%d=%s", object->slot, object->key);
    }
    char *const name = Memory_Alloc(size);
    size_t length = snprintf(name, size, "%s", declared->name);
    for (int32_t i = 0; i < declared->objects->count; i++) {
        const M_WAD2_OBJECT *const object = Vector_Get(declared->objects, i);
        length += snprintf(
            name + length, size - length, ":%d=%s", object->slot, object->key);
    }
    Memory_Free(declared->name);
    declared->name = name;
}

static void M_Shutdown(void)
{
    Inject_Cleanup();
    M_ClearDeclared();
    M_FreePayloadCache();
    if (m_PayloadCacheMutex != nullptr) {
        SDL_DestroyMutex(m_PayloadCacheMutex);
        m_PayloadCacheMutex = nullptr;
    }
    if (m_VfsMutex != nullptr) {
        SDL_DestroyMutex(m_VfsMutex);
        m_VfsMutex = nullptr;
    }
}

void Inject_RegisterTester(
    const INJECTION_TEST_TYPE type,
    bool (*test_func)(const INJECTION_CONTEXT *, const INJECTION *injection))
{
    m_Testers[type] = test_func;
}

void Inject_RegisterHandler(
    const INJECTION_CHUNK_TYPE type,
    void (*handle_func)(const INJECTION_CONTEXT *, INJECTION_CHUNK chunk))
{
    m_Handlers[type] = handle_func;
}

void Inject_RegisterPaletteMap(const uint16_t *palette_map, const int32_t size)
{
    Memory_FreePointer(&m_PaletteMap);
    m_PaletteMap = Memory_Alloc(size * sizeof(int16_t));
    m_PaletteMapSize = size;
    memcpy(m_PaletteMap, palette_map, size * sizeof(int16_t));
}

uint16_t Inject_GetPaletteIndex(const uint16_t index)
{
    ASSERT(index < m_PaletteMapSize);
    return m_PaletteMap == nullptr ? 0 : m_PaletteMap[index];
}

void Inject_SetDeclarationCollector(void (*const collect)(void))
{
    m_CollectDeclared = collect;
}

void Inject_AddDeclaredInjection(
    const char *const name, const char *const dir, const int32_t mod)
{
    char *const path = M_FindModPath(name, dir, mod);
    if (path == nullptr) {
        return;
    }
    M_AddDeclared(path, nullptr, mod);
}

RESULT Inject_AddDeclaredWad2Object(
    const char *const name, const char *const dir, const int32_t mod,
    const int32_t slot, const char *const key)
{
    char *path = M_FindModPath(name, dir, mod);
    if (path == nullptr) {
        return FAIL("no injection named '%s' was found", name);
    }

    M_DECLARED *declared = nullptr;
    for (int32_t i = 0; m_Declared != nullptr && i < m_Declared->count; i++) {
        M_DECLARED *const entry = Vector_Get(m_Declared, i);
        if (entry->objects != nullptr && entry->mod == mod
            && strcmp(entry->path, path) == 0) {
            declared = entry;
            break;
        }
    }
    if (declared == nullptr) {
        declared =
            M_AddDeclared(path, Vector_Create(sizeof(M_WAD2_OBJECT)), mod);
    } else {
        Memory_Free(path);
    }

    int32_t idx = 0;
    for (; idx < declared->objects->count; idx++) {
        const M_WAD2_OBJECT *const object = Vector_Get(declared->objects, idx);
        if (object->slot == slot) {
            FAIL_IF(
                strcmp(object->key, key) != 0,
                "%s: slot %d is inserted as %s, skipping %s", declared->name,
                slot, object->key, key);
            return OK;
        }
        if (object->slot > slot) {
            break;
        }
    }
    const M_WAD2_OBJECT object = {
        .slot = slot,
        .key = Memory_DupStr(key),
    };
    Vector_Insert(declared->objects, idx, (void *)&object);
    return OK;
}

void Inject_CollectDeclarations(void)
{
    M_ClearDeclared();
    if (m_CollectDeclared != nullptr) {
        m_CollectDeclared();
    }
    for (int32_t i = 0; m_Declared != nullptr && i < m_Declared->count; i++) {
        M_DECLARED *const declared = Vector_Get(m_Declared, i);
        if (declared->objects != nullptr) {
            M_NameWad2(declared);
        }
    }
}

int32_t Inject_GetDeclaredCount(void)
{
    return m_Declared == nullptr ? 0 : m_Declared->count;
}

const char *Inject_GetDeclaredName(const int32_t idx)
{
    return M_GetDeclared(idx)->name;
}

const char *Inject_GetDeclaredFile(const int32_t idx)
{
    return M_GetDeclared(idx)->path;
}

void Inject_InitLevel(const GF_LEVEL *const level, const INJECTION_MODE mode)
{
    m_Context.mode = mode;
    Inject_CollectDeclarations();
    m_NumInjections = level->injections.count + Inject_GetDeclaredCount();
    if (m_NumInjections == 0) {
        M_PrunePayloadCache();
        return;
    }

    if (m_PayloadCacheMutex == nullptr) {
        m_PayloadCacheMutex = SDL_CreateMutex();
    }
    if (m_VfsMutex == nullptr) {
        m_VfsMutex = SDL_CreateMutex();
    }

    BENCHMARK benchmark = Benchmark_Start();

    m_Injections = Memory_Alloc(sizeof(INJECTION) * m_NumInjections);
    if (m_NumInjections > 1) {
        M_LOAD_JOB *const jobs =
            Memory_Alloc(sizeof(M_LOAD_JOB) * m_NumInjections);

        THREAD_POOL *const pool = ThreadPool_GetShared();
        ASSERT(pool != nullptr);
        for (int32_t i = 0; i < m_NumInjections; i++) {
            jobs[i] = (M_LOAD_JOB) {
                .injection = &m_Injections[i],
                .path = M_GetInjectionPath(level, i),
                .declared = M_GetInjectionDeclaration(level, i),
            };
            ThreadPool_AddJob(pool, M_LoadInjectionJob, &jobs[i]);
        }

        ThreadPool_Wait(pool);

        Memory_Free(jobs);
    } else {
        M_LoadFromFile(
            &m_Injections[0], M_GetInjectionPath(level, 0),
            M_GetInjectionDeclaration(level, 0));
    }

    for (int32_t i = 0; i < m_NumInjections; i++) {
        M_InitialiseInjection(&m_Injections[i]);
    }
    M_PrunePayloadCache();

    if (m_Context.mode != INJECTION_MODE_STATS) {
        Benchmark_End(&benchmark, nullptr);
    }
}

void Inject_AppendInjection(TRX_FILE *const file)
{
    m_Injections =
        Memory_Realloc(m_Injections, sizeof(INJECTION) * (m_NumInjections + 1));
    INJECTION *const injection = &m_Injections[m_NumInjections++];
    memset(injection, 0, sizeof(INJECTION));
    M_ReadFile(injection, file, nullptr);
    M_InitialiseInjection(injection);
}

void Inject_AllInjections(void)
{
    if (m_Injections == nullptr) {
        return;
    }

    BENCHMARK benchmark = Benchmark_Start();

    for (int32_t i = 0; i < m_NumInjections; i++) {
        INJECTION *const injection = &m_Injections[i];
        if (!injection->relevant) {
            continue;
        }

        // Allow checks to be done on an injection's applicability after the
        // main level data has loaded.
        if (!M_IsApplicable(injection)) {
            LOG_WARNING(
                "Injection type %d is not applicable to the current level",
                injection->type);
            continue;
        }

        if (m_Context.mode != INJECTION_MODE_STATS) {
            LOG_DEBUG("Processing %s", injection->path);
        }

        // Cache the current status to allow individual handlers to increment
        // counts but still have access to current indices as required.
        m_CachedInfo = *Level_Context_GetInfo();

        const int32_t num_chunks = File_ReadS32(injection->fp);
        for (int32_t j = 0; j < num_chunks; j++) {
            const INJECTION_CHUNK chunk = M_ReadChunk(injection);
            if (chunk.type < 0 || chunk.type >= ICT_NUMBER_OF
                || m_Handlers[chunk.type] == nullptr || chunk.version > 1) {
                LOG_WARNING(
                    "Unrecognised chunk type %d version %d", chunk.type,
                    chunk.version);
                File_Skip(injection->fp, chunk.total_size);
                continue;
            }

            m_Handlers[chunk.type](&m_Context, chunk);
        }

        ASSERT(File_BytesLeft(injection->fp) == 0);
    }

    if (m_Context.mode != INJECTION_MODE_STATS) {
        Benchmark_End(&benchmark, nullptr);
    }
}

void Inject_Cleanup(void)
{
    if (m_Injections == nullptr) {
        return;
    }

    BENCHMARK benchmark = Benchmark_Start();

    for (int32_t i = 0; i < m_NumInjections; i++) {
        INJECTION *const injection = &m_Injections[i];
        if (injection->fp != nullptr) {
            File_Close(injection->fp);
        }
        Memory_FreePointer(&injection->path);
        Memory_FreePointer(&injection->symbols);
        injection->num_symbols = 0;
    }

    for (int32_t i = 0; i < IDT_NUMBER_OF; i++) {
        m_DataCounts[i] = 0;
    }
    m_MaxStaticObject3DId = -1;
    m_MaxStaticObject2DId = -1;

    Memory_FreePointer(&m_Injections);
    Memory_FreePointer(&m_PaletteMap);
    m_NumInjections = 0;
    m_CachedInfo = (LEVEL_CONTEXT_INFO) {};

    if (m_RoomMeta != nullptr) {
        Vector_Free(m_RoomMeta);
        m_RoomMeta = nullptr;
    }

    Benchmark_End(&benchmark, nullptr);
}

INJECTION_ROOM_META Inject_GetRoomMeta(const int32_t room_index)
{
    INJECTION_ROOM_META summed_meta = {};
    if (m_RoomMeta == nullptr) {
        return summed_meta;
    }

    for (int32_t i = 0; i < m_RoomMeta->count; i++) {
        const INJECTION_ROOM_META *const meta = Vector_Get(m_RoomMeta, i);
        if (meta->room_index != room_index) {
            continue;
        }

        summed_meta.num_vertices += meta->num_vertices;
        summed_meta.num_quads += meta->num_quads;
        summed_meta.num_triangles += meta->num_triangles;
        summed_meta.num_static_2ds += meta->num_static_2ds;
        summed_meta.num_static_3ds += meta->num_static_3ds;
        summed_meta.num_sectors += meta->num_sectors;
    }

    return summed_meta;
}

int32_t Inject_GetDataCount(const INJECTION_DATA_TYPE type)
{
    return m_DataCounts[type];
}

int32_t Inject_GetMaxStaticObject3DId(void)
{
    return m_MaxStaticObject3DId;
}

int32_t Inject_GetMaxStaticObject2DId(void)
{
    return m_MaxStaticObject2DId;
}

LEVEL_CONTEXT_INFO Inject_GetCachedInfo(void)
{
    return m_CachedInfo;
}

REGISTER_SUBSYSTEM(.shutdown = M_Shutdown)
