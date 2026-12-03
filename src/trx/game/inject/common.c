#include <trx/game/inject/common.h>

#include <trx/config.h>
#include <trx/config/registry.h>
#include <trx/core/benchmark.h>
#include <trx/core/file.h>
#include <trx/core/memory.h>
#include <trx/core/strings.h>
#include <trx/core/subsystem.h>
#include <trx/core/thread_pool.h>
#include <trx/core/vector.h>
#include <trx/debug.h>
#include <trx/game/catalog/manager.h>
#include <trx/game/inject2/mods.h>
#include <trx/game/inject2/pack.h>
#include <trx/game/items.h>
#include <trx/game/level.h>
#include <trx/game/paths.h>
#include <trx/game/rooms.h>
#include <trx/game/savegame.h>
#include <trx/version.h>

#include <string.h>
#include <zlib.h>

#define M_VIRTUAL_NAME "virtual_injection"
#define M_MAX_SYMBOL_NAME 256

typedef struct {
    INJECTION *injection;
    const char *path;
} M_LOAD_JOB;

// Where a mod that a level section names loads among the injections.
typedef struct {
    int32_t slot;
    bool emitted;
    bool visiting;
} M_MOD_PLACE;

static bool (*m_Testers[ITT_NUMBER_OF])(
    const INJECTION_CONTEXT *, const INJECTION *injection) = {};
static void (*m_Handlers[ICT_NUMBER_OF])(
    const INJECTION_CONTEXT *, INJECTION_CHUNK chunk) = {};

static INJECTION_CONTEXT m_Context = {};
static int32_t m_NumInjections = 0;
static INJECTION *m_Injections = nullptr;

// Store the injections declared by scripts for the current level.
static VECTOR *m_DeclaredPaths = nullptr;
static void (*m_CollectDeclared)(void) = nullptr;

static int32_t m_DataCounts[IDT_NUMBER_OF] = {};
static int32_t m_MaxStaticObject3DId = -1;
static int32_t m_MaxStaticObject2DId = -1;
static VECTOR *m_RoomMeta = nullptr;
static LEVEL_CONTEXT_INFO m_CachedInfo = {};
static VECTOR *m_Claims = nullptr; // INJECT_CLAIM
static int32_t m_ClaimOwner = -1;
static uint16_t *m_PaletteMap = nullptr;

static size_t m_PaletteMapSize = 0;
static bool m_PaletteMissWarned = false;

// Returns the value of a boolean option that mods declare. A game whose mods
// do not declare it has no setting for it, and the fallback holds.
static bool M_IsOptionOn(const char *const name, const bool fallback)
{
    const CONFIG_OPTION *const option = Config_FindOption(name);
    return option != nullptr && option->value.type == TVT_BOOL
        ? option->value.as_bool
        : fallback;
}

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
        return M_IsOptionOn("gameplay.fix_floor_data_issues", true);

    case IFT_ITEM_POSITION:
        return M_IsOptionOn("visuals.fix_item_rots", true);

    case IFT_TEXTURE_FIX:
        return g_Config.visuals.fix_texture_issues;

    case IFT_ALTER_ANIM_SPRITE:
        return g_Config.visuals.fix_animated_sprites == (g_TRVersion >= 2);

    case IFT_PS1_SFX:
        return g_Config.audio.enable_ps1_sfx;

    case IFT_PS1_ENEMY: {
        if (!M_IsOptionOn("gameplay.restore_ps1_enemies", false)) {
            return false;
        }
        return !SG_Manager_IsBoundSlotLegacy();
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
                File_Skip(file, sizeof(int16_t));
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

static void M_ReadFile(INJECTION *const injection, TRX_FILE *const file)
{
    const char *const inj_name = M_VIRTUAL_NAME;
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

// Sets up an injection from a mod in the pack and reports whether the path
// names one.
static bool M_LoadFromPack(
    INJECTION *const injection, const char *const file_name)
{
    const INJECT2_ENTRY *const entry = Inject2_Pack_Find(file_name);
    if (entry == nullptr) {
        return false;
    }
    injection->path = Memory_DupStr(file_name);
    injection->version = INJ_CURRENT_VERSION;
    injection->type = entry->file_type;
    injection->trxi = true;
    injection->from_pack = true;
    injection->relevant = M_IsRelevant(&m_Context, entry->file_type)
        && Inject2_Mods_IsPathLoadable(file_name)
        && (entry->when == nullptr || Inject2_Mods_IsGateOpen(entry->when));
    if (injection->relevant) {
        injection->fp = File_OpenBuffer((const char *)entry->data, entry->size);
        File_SetSoftFailure(injection->fp, true);
    }
    return true;
}

static void M_LoadFromFile(
    INJECTION *const injection, const char *const file_name)
{
    if (M_LoadFromPack(injection, file_name)) {
        return;
    }
    if (file_name == nullptr) {
        LOG_ERROR("an injection that the level lists was not found");
    } else {
        LOG_ERROR(
            "%s is a standalone injection file, which TRX does not read. Put "
            "its content in a mod folder with a mod.txt instead.",
            file_name);
    }
}

static void M_LoadInjectionJob(void *const user_data)
{
    const M_LOAD_JOB *const job = user_data;
    M_LoadFromFile(job->injection, job->path);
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

static void M_ClearDeclared(void)
{
    if (m_DeclaredPaths == nullptr) {
        return;
    }
    for (int32_t i = 0; i < m_DeclaredPaths->count; i++) {
        char *path = *(char **)Vector_Get(m_DeclaredPaths, i);
        Memory_Free(path);
    }
    Vector_Free(m_DeclaredPaths);
    m_DeclaredPaths = nullptr;
}

// Return the unresolved path of an injection that the gameflow or a script
// lists for the level: the ones listed for all levels, then the ones listed
// for the level, then the ones scripts declare.
static const char *M_GetListedPath(
    const GF_LEVEL *const level, const int32_t idx)
{
    const int32_t inherited = level->injections.inherited;
    if (idx < inherited) {
        return level->injections.data_paths[idx];
    }
    return idx < level->injections.count
        ? level->injections.data_paths[idx]
        : Inject_GetDeclaredPath(idx - level->injections.count);
}

// Return the length of the id that a mod path names: the path without its
// prefix and without the level file of a payload for one level.
static size_t M_GetModIdLength(const char *const path)
{
    const char *const at = strchr(path, '@');
    return at != nullptr ? (size_t)(at - path) : strlen(path);
}

// Return whether the path belongs to the mod with the id.
static bool M_IsPathOfMod(const char *const path, const char *const id)
{
    const size_t prefix = strlen(INJECT2_PATH_PREFIX);
    if (path == nullptr || strncmp(path, INJECT2_PATH_PREFIX, prefix) != 0) {
        return false;
    }
    const char *const name = path + prefix;
    return M_GetModIdLength(name) == strlen(id)
        && strncmp(name, id, strlen(id)) == 0;
}

// Return the index of the listed injection a mod must follow: the last listed
// injection that one of the mods it requires makes, or -1.
static int32_t M_FindAnchor(
    const VECTOR *const level_mods, M_MOD_PLACE *const places,
    char *const *const listed, const int32_t listed_count, const int32_t mod)
{
    const INJECT2_LEVEL_MOD *const level_mod = Vector_Get(level_mods, mod);
    if (level_mod->requires == nullptr || places[mod].visiting) {
        return -1;
    }
    places[mod].visiting = true;
    int32_t anchor = -1;
    char *const lines = Memory_DupStr(level_mod->requires);
    for (char *id = strtok(lines, "\n"); id != nullptr;
         id = strtok(nullptr, "\n")) {
        for (int32_t i = 0; i < listed_count; i++) {
            if (M_IsPathOfMod(listed[i], id) && i > anchor) {
                anchor = i;
            }
        }
        for (int32_t i = 0; i < level_mods->count; i++) {
            const INJECT2_LEVEL_MOD *const other = Vector_Get(level_mods, i);
            if (i != mod && M_IsPathOfMod(other->path, id)) {
                const int32_t other_anchor =
                    M_FindAnchor(level_mods, places, listed, listed_count, i);
                anchor = MAX(anchor, other_anchor);
            }
        }
    }
    Memory_Free(lines);
    places[mod].visiting = false;
    return anchor;
}

// Emit a mod after the mods it requires that load at the same place.
static void M_EmitMod(
    const VECTOR *const level_mods, M_MOD_PLACE *const places, char **const out,
    int32_t *const out_count, const int32_t mod)
{
    if (places[mod].emitted) {
        return;
    }
    places[mod].emitted = true;
    const INJECT2_LEVEL_MOD *const level_mod = Vector_Get(level_mods, mod);
    if (level_mod->requires != nullptr) {
        char *const lines = Memory_DupStr(level_mod->requires);
        for (char *id = strtok(lines, "\n"); id != nullptr;
             id = strtok(nullptr, "\n")) {
            for (int32_t i = 0; i < level_mods->count; i++) {
                const INJECT2_LEVEL_MOD *const other =
                    Vector_Get(level_mods, i);
                if (i != mod && M_IsPathOfMod(other->path, id)
                    && places[i].slot == places[mod].slot) {
                    M_EmitMod(level_mods, places, out, out_count, i);
                }
            }
        }
        Memory_Free(lines);
    }
    out[(*out_count)++] = Inject2_Pack_Resolve(level_mod->path);
}

// Return the resolved paths of the injections a level loads, in load order:
// the ones the gameflow lists for all levels, then the mods whose sections name
// the level, then the rest that the gameflow lists for the level, then the
// ones scripts declare. A mod that requires another loads after it, wherever
// the required mod loads.
static char **M_GetInjectionPaths(
    const GF_LEVEL *const level, const VECTOR *const level_mods)
{
    const int32_t inherited = level->injections.inherited;
    const int32_t listed_count =
        level->injections.count + Inject_GetDeclaredCount();
    const int32_t mod_count = level_mods != nullptr ? level_mods->count : 0;

    // Resolved here, on one thread: the workers that load them only read the
    // pack.
    char **const listed = Memory_Alloc(sizeof(char *) * MAX(listed_count, 1));
    for (int32_t i = 0; i < listed_count; i++) {
        listed[i] = Inject2_Pack_Resolve(M_GetListedPath(level, i));
    }

    M_MOD_PLACE *const places =
        Memory_Alloc(sizeof(M_MOD_PLACE) * MAX(mod_count, 1));
    for (int32_t i = 0; i < mod_count; i++) {
        places[i].slot =
            MAX(M_FindAnchor(level_mods, places, listed, listed_count, i) + 1,
                inherited);
    }

    char **const paths =
        Memory_Alloc(sizeof(char *) * (listed_count + mod_count));
    int32_t count = 0;
    for (int32_t slot = 0; slot <= listed_count; slot++) {
        for (int32_t i = 0; i < mod_count; i++) {
            if (places[i].slot == slot) {
                M_EmitMod(level_mods, places, paths, &count, i);
            }
        }
        if (slot < listed_count) {
            paths[count++] = listed[slot];
        }
    }
    Memory_Free(places);
    Memory_Free(listed);
    return paths;
}

// Returns the owner name of an injection: the id of its mod, or its path.
static char *M_GetOwnerName(const char *const path)
{
    const size_t prefix = strlen(INJECT2_PATH_PREFIX);
    if (path == nullptr) {
        return Memory_DupStr("?");
    }
    if (strncmp(path, INJECT2_PATH_PREFIX, prefix) != 0) {
        return Memory_DupStr(path);
    }
    const char *const name = path + prefix;
    return String_Format("%.*s", (int32_t)M_GetModIdLength(name), name);
}

// Fills ordered[a * count + b] with whether owner a requires owner b, directly
// or through other owners.
static void M_GetOwnerOrder(
    char *const *const names, const int32_t count, bool *const ordered)
{
    for (int32_t a = 0; a < count; a++) {
        const char *const requires = Inject2_Pack_GetRequires(names[a]);
        if (requires == nullptr) {
            continue;
        }
        char *const lines = Memory_DupStr(requires);
        for (char *id = strtok(lines, "\n"); id != nullptr;
             id = strtok(nullptr, "\n")) {
            for (int32_t b = 0; b < count; b++) {
                if (strcmp(names[b], id) == 0) {
                    ordered[a * count + b] = true;
                }
            }
        }
        Memory_Free(lines);
    }
    for (int32_t k = 0; k < count; k++) {
        for (int32_t a = 0; a < count; a++) {
            for (int32_t b = 0; b < count; b++) {
                ordered[a * count + b] |=
                    ordered[a * count + k] && ordered[k * count + b];
            }
        }
    }
}

static const char *M_GetRoomPartName(const INJECT_ROOM_PART part)
{
    switch (part) {
    case INJECT_ROOM_PART_VERTICES:
        return "vertex";
    case INJECT_ROOM_PART_QUADS:
        return "quad";
    case INJECT_ROOM_PART_TRIANGLES:
        return "triangle";
    case INJECT_ROOM_PART_SPRITES:
        return "sprite";
    case INJECT_ROOM_PART_STATICS:
        return "static";
    }
    return "?";
}

static const char *M_GetSlotKindName(const INJECT_SLOT_KIND kind)
{
    switch (kind) {
    case INJECT_SLOT_OBJECT:
        return "object";
    case INJECT_SLOT_STATIC_3D:
        return "static 3D";
    case INJECT_SLOT_STATIC_2D:
        return "static 2D";
    }
    return "?";
}

static void M_LogOverlap(
    const INJECT_OVERLAP *const overlap, char *const *const names)
{
    const INJECT_CLAIM *const a = &overlap->first;
    const INJECT_CLAIM *const b = &overlap->second;
    const char *const name_a = names[a->owner];
    const char *const name_b = names[b->owner];
    switch (a->type) {
    case INJECT_CLAIM_ROOM_INDEX:
    case INJECT_CLAIM_ROOM_GROWTH:
        LOG_WARNING(
            "Mod %s uses new %s %d of room %d, and mod %s also adds to that "
            "room; neither mod requires the other",
            name_a, M_GetRoomPartName(a->key[1]), a->key[2], a->key[0], name_b);
        break;
    case INJECT_CLAIM_ANIM_COMMANDS:
        LOG_WARNING(
            "Mods %s and %s both replace the commands of anim %d of object "
            "%d; neither mod requires the other",
            name_a, name_b, a->key[1], a->key[0]);
        break;
    case INJECT_CLAIM_ITEM:
        LOG_WARNING(
            "Mods %s and %s both edit item %d; neither mod requires the other",
            name_a, name_b, a->key[0]);
        break;
    case INJECT_CLAIM_SLOT:
        LOG_WARNING(
            "Mods %s and %s both replace %s slot %d; neither mod requires the "
            "other",
            name_a, name_b, M_GetSlotKindName(a->key[0]), a->key[1]);
        break;
    case INJECT_CLAIM_TEXTURE:
        LOG_WARNING(
            "Mods %s and %s both edit texture page %d at %d,%d; neither mod "
            "requires the other",
            name_a, name_b, a->key[0], MAX(a->key[1], b->key[1]),
            MAX(a->key[2], b->key[2]));
        break;
    }
}

// Logs a warning for each overlap of two mods that the claims of the applied
// injections show.
static void M_CheckOverlaps(char *const *const names, const int32_t count)
{
    if (m_Claims->count == 0) {
        return;
    }
    bool *const ordered = Memory_Alloc(sizeof(bool) * count * count);
    M_GetOwnerOrder(names, count, ordered);

    INJECT_OVERLAP overlaps[32];
    const int32_t max_out = ARRAY_SIZE(overlaps);
    const int32_t found = Inject_FindOverlaps(
        Vector_GetData(m_Claims), m_Claims->count, ordered, count, overlaps,
        max_out);
    for (int32_t i = 0; i < MIN(found, max_out); i++) {
        M_LogOverlap(&overlaps[i], names);
    }
    if (found > max_out) {
        LOG_WARNING("%d more overlaps of mods are not listed", found - max_out);
    }
    Memory_Free(ordered);
}

// Gives each injection the index of its owner, so that the injections of one
// mod share it, and returns the names of the owners.
static char **M_GetOwners(int32_t *const owners, int32_t *const out_count)
{
    char **const names = Memory_Alloc(sizeof(char *) * m_NumInjections);
    int32_t count = 0;
    for (int32_t i = 0; i < m_NumInjections; i++) {
        char *const name = M_GetOwnerName(m_Injections[i].path);
        owners[i] = -1;
        for (int32_t j = 0; j < count && owners[i] < 0; j++) {
            if (strcmp(names[j], name) == 0) {
                owners[i] = j;
            }
        }
        if (owners[i] < 0) {
            owners[i] = count;
            names[count++] = name;
        } else {
            Memory_Free(name);
        }
    }
    *out_count = count;
    return names;
}

static void M_Shutdown(void)
{
    Inject_Cleanup();
    M_ClearDeclared();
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

void Inject_AddDeclaredInjection(const char *const name, const char *const dir)
{
    char *own = nullptr;
    if (dir != nullptr && strpbrk(name, "/\\") == nullptr) {
        char *beside = String_Format("%s/%s", dir, name);
        own = GamePath_ResolveCase(beside);
        Memory_FreePointer(&beside);
    }
    if (own == nullptr) {
        own = Inject2_Pack_DeferName(name);
        if (own == nullptr) {
            LOG_WARNING("no injection named '%s' was found", name);
            return;
        }
    }
    if (m_DeclaredPaths == nullptr) {
        m_DeclaredPaths = Vector_Create(sizeof(char *));
    }
    Vector_Add(m_DeclaredPaths, &own);
}

void Inject_CollectDeclarations(void)
{
    M_ClearDeclared();
    if (m_CollectDeclared != nullptr) {
        m_CollectDeclared();
    }
}

int32_t Inject_GetDeclaredCount(void)
{
    return m_DeclaredPaths == nullptr ? 0 : m_DeclaredPaths->count;
}

const char *Inject_GetDeclaredPath(const int32_t idx)
{
    ASSERT(m_DeclaredPaths != nullptr && idx < m_DeclaredPaths->count);
    return *(char **)Vector_Get(m_DeclaredPaths, idx);
}

void Inject_MapPaletteIndices(
    uint8_t *const output, const uint8_t *const input, const size_t count)
{
    const uint16_t *const map = m_PaletteMap;
    const size_t size = m_PaletteMapSize;
    size_t miss_count = 0;
    for (size_t i = 0; i < count; i++) {
        const size_t index = input[i];
        if (map == nullptr || index >= size) {
            output[i] = 0;
            miss_count++;
        } else {
            output[i] = (uint8_t)map[index];
        }
    }
    if (miss_count != 0 && !m_PaletteMissWarned) {
        LOG_WARNING(
            "%zu texture page pixels use colors outside the palette, using "
            "color 0 instead",
            miss_count);
        m_PaletteMissWarned = true;
    }
}

void Inject_InitLevel(const GF_LEVEL *const level, const INJECTION_MODE mode)
{
    m_Context.mode = mode;
    Inject_CollectDeclarations();
    Inject2_Pack_Init();
    Inject2_Mods_Validate();
    VECTOR *level_mods = Inject2_Pack_FindLevelMods(level->path);
    m_NumInjections = level->injections.count + Inject_GetDeclaredCount()
        + (level_mods != nullptr ? level_mods->count : 0);
    if (m_NumInjections == 0) {
        return;
    }

    BENCHMARK benchmark = Benchmark_Start();

    char **const paths = M_GetInjectionPaths(level, level_mods);
    for (int32_t i = 0; level_mods != nullptr && i < level_mods->count; i++) {
        INJECT2_LEVEL_MOD *const level_mod = Vector_Get(level_mods, i);
        Memory_Free(level_mod->path);
        Memory_Free(level_mod->requires);
    }
    if (level_mods != nullptr) {
        Vector_Free(level_mods);
    }

    m_Injections = Memory_Alloc(sizeof(INJECTION) * m_NumInjections);
    if (m_NumInjections > 1) {
        M_LOAD_JOB *const jobs =
            Memory_Alloc(sizeof(M_LOAD_JOB) * m_NumInjections);

        THREAD_POOL *const pool = ThreadPool_GetShared();
        ASSERT(pool != nullptr);
        for (int32_t i = 0; i < m_NumInjections; i++) {
            jobs[i] = (M_LOAD_JOB) {
                .injection = &m_Injections[i],
                .path = paths[i],
            };
            ThreadPool_AddJob(pool, M_LoadInjectionJob, &jobs[i]);
        }

        ThreadPool_Wait(pool);

        Memory_Free(jobs);
    } else {
        M_LoadFromFile(&m_Injections[0], paths[0]);
    }
    for (int32_t i = 0; i < m_NumInjections; i++) {
        Memory_FreePointer(&paths[i]);
    }
    Memory_Free(paths);

    for (int32_t i = 0; i < m_NumInjections; i++) {
        M_InitialiseInjection(&m_Injections[i]);
    }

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
    M_ReadFile(injection, file);
    M_InitialiseInjection(injection);
}

void Inject_AllInjections(void)
{
    if (m_Injections == nullptr) {
        return;
    }

    BENCHMARK benchmark = Benchmark_Start();

    int32_t *const owners = Memory_Alloc(sizeof(int32_t) * m_NumInjections);
    int32_t owner_count = 0;
    char **const owner_names = M_GetOwners(owners, &owner_count);
    m_Claims = Vector_Create(sizeof(INJECT_CLAIM));
    for (int32_t i = 0; i < m_NumInjections; i++) {
        INJECTION *const injection = &m_Injections[i];
        if (!injection->relevant) {
            continue;
        }
        m_ClaimOwner = owners[i];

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
    m_ClaimOwner = -1;

    if (m_Context.mode != INJECTION_MODE_STATS) {
        M_CheckOverlaps(owner_names, owner_count);
    }
    Vector_Free(m_Claims);
    m_Claims = nullptr;
    for (int32_t i = 0; i < owner_count; i++) {
        Memory_Free(owner_names[i]);
    }
    Memory_Free(owner_names);
    Memory_Free(owners);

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
    m_PaletteMissWarned = false;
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

void Inject_Claim(INJECT_CLAIM claim)
{
    if (m_Claims == nullptr || m_ClaimOwner < 0) {
        return;
    }
    claim.owner = m_ClaimOwner;
    Vector_Add(m_Claims, &claim);
}

LEVEL_CONTEXT_INFO Inject_GetCachedInfo(void)
{
    return m_CachedInfo;
}

REGISTER_SUBSYSTEM(.shutdown = M_Shutdown)
