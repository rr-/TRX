#include <trx/game/inject2/pack.h>

#include <trx/core/benchmark.h>
#include <trx/core/file.h>
#include <trx/core/filesystem.h>
#include <trx/core/hash.h>
#include <trx/core/log.h>
#include <trx/core/memory.h>
#include <trx/core/strings.h>
#include <trx/core/vector.h>
#include <trx/game/inject2/compile.h>
#include <trx/game/paths.h>
#include <trx/version.h>

#include <stdlib.h>
#include <string.h>

#define M_MAGIC 0x4B435032 // "2PCK"
#define M_VERSION 9

#define M_FAILED_TYPE ((uint32_t)-1)
#define M_DEFER_PREFIX "inject2?:"

// A mod found in a mods folder, before it is compiled. The tier counts the
// search folders from the last, so the shipped mods have tier 0.
typedef struct {
    char *id;
    char *dir;
    int32_t tier;
} M_SOURCE;

// A compiled payload of the pack. A mod makes one for the calls that apply to
// any level, and one for each level file that its sections name. The id of
// the latter is the id of the mod, "@", and the file name.
typedef struct {
    char *id;
    char *level;
    char *requires;
    char *when;
    INJECT2_ENTRY entry;
} M_MOD;

typedef struct {
    char *id;
    char *reason;
} M_FAILURE;

typedef struct {
    char *path;
    uint64_t size;
    uint64_t mtime;
    INJECT2_PAYLOAD payload;
    INJECT2_ENTRY entry;
} M_LOOSE;

// The catalogs that a mod names slots through.
static const char *m_CatalogFiles[] = {
    "catalog_objects.csv",    "catalog_music.csv",
    "catalog_samples.csv",    "catalog_lara_states.csv",
    "catalog_lara_anims.csv", "catalog_item_actions.csv",
};

static VECTOR *m_Sources = nullptr; // M_SOURCE
static VECTOR *m_Mods = nullptr; // M_MOD
static VECTOR *m_Failures = nullptr; // M_FAILURE
// Mods named by path rather than by id, such as those a script declares
// beside itself. Compiled on first use and kept for the session.
static VECTOR *m_Loose = nullptr; // M_LOOSE
static char *m_DirsKey = nullptr;
static uint8_t *m_PackData = nullptr;

// Lists the mods in the injection directories, the first directory winning
// where two hold a mod of the same id.
static void M_Scan(VECTOR *const dirs)
{
    for (int32_t d = 0; d < dirs->count; d++) {
        const char *const root = *(char **)Vector_Get(dirs, d);
        FS_DIR *const handle = FS_OpenDirectory(root);
        if (handle == nullptr) {
            continue;
        }
        const char *name;
        while ((name = FS_ReadDirectory(handle)) != nullptr) {
            if (name[0] == '.') {
                continue;
            }
            char *const dir = String_Format("%s/%s", root, name);
            const size_t len = strlen(name);
            const bool is_zip = len > 4 && strcmp(name + len - 4, ".zip") == 0;
            char *const id = is_zip
                ? String_Format("%.*s", (int)(len - 4), name)
                : Memory_DupStr(name);
            char *const manifest = String_Format("%s/mod.txt", dir);
            bool known = false;
            for (int32_t i = 0; i < m_Sources->count; i++) {
                known |=
                    strcmp(((M_SOURCE *)Vector_Get(m_Sources, i))->id, id) == 0;
            }
            if (!known && (is_zip || FS_Exists(manifest))) {
                const M_SOURCE source = {
                    .id = id,
                    .dir = dir,
                    .tier = dirs->count - 1 - d,
                };
                Vector_Add(m_Sources, (void *)&source);
            } else {
                Memory_Free(id);
                Memory_Free(dir);
            }
            Memory_Free(manifest);
        }
        FS_CloseDirectory(handle);
    }
}

static int M_CompareSources(const void *const a, const void *const b)
{
    return strcmp(((const M_SOURCE *)a)->id, ((const M_SOURCE *)b)->id);
}

// Returns a number that changes when what a compiled mod holds can change
// without the mod changing: the pack format, the game, the compiler and the
// catalogs.
static uint64_t M_GetCompilerKey(void)
{
    uint64_t hash = Hash_FNV1a64_Init();
    hash = Hash_FNV1a64_UpdateU32(hash, M_VERSION);
    hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)g_TRVersion);
    hash = Hash_FNV1a64_UpdateU64(hash, Inject2_Compile_GetVersion());
    for (size_t i = 0; i < sizeof(m_CatalogFiles) / sizeof(m_CatalogFiles[0]);
         i++) {
        const char *const path =
            GamePath_TryResolve(GAME_DYNAMIC_PATH_CATALOG, m_CatalogFiles[i]);
        uint64_t size = 0;
        uint64_t mtime = 0;
        if (path != nullptr) {
            FS_GetMeta(path, &size, &mtime);
        }
        hash = Hash_FNV1a64_UpdateString(hash, m_CatalogFiles[i]);
        hash = Hash_FNV1a64_UpdateU64(hash, size);
        hash = Hash_FNV1a64_UpdateU64(hash, mtime);
    }
    return hash;
}

// Returns a number that changes when the compiler or the set of mods changes.
// The pack lists the files that the compile of each mod read, and a change to
// one of those files is found by M_ReadInputs.
static uint64_t M_Fingerprint(void)
{
    uint64_t hash = Hash_FNV1a64_Init();
    hash = Hash_FNV1a64_UpdateU64(hash, M_GetCompilerKey());
    for (int32_t i = 0; i < m_Sources->count; i++) {
        const M_SOURCE *const mod = Vector_Get(m_Sources, i);
        hash = Hash_FNV1a64_UpdateString(hash, mod->id);
        hash = Hash_FNV1a64_UpdateString(hash, mod->dir);
    }
    return hash;
}

// Gives the size and the time of a file, or a size of UINT64_MAX when the file
// does not exist.
static void M_GetInputMeta(
    const char *const path, uint64_t *const size, uint64_t *const mtime)
{
    *mtime = 0;
    if (!FS_GetMeta(path, size, mtime)) {
        *size = UINT64_MAX;
    }
}

// Returns whether each file that the pack lists still has the size and the
// time that the pack gives, and moves p past the list.
static bool M_ReadInputs(const uint8_t **const p, const uint8_t *const end)
{
    uint32_t count;
    if (*p + 4 > end) {
        return false;
    }
    memcpy(&count, *p, 4);
    *p += 4;
    bool is_current = true;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t length;
        uint64_t meta[2];
        if (*p + 20 > end) {
            return false;
        }
        memcpy(&length, *p, 4);
        memcpy(meta, *p + 4, 16);
        *p += 20;
        if (*p + length > end) {
            return false;
        }
        if (is_current) {
            char *const path = Memory_Alloc(length + 1);
            memcpy(path, *p, length);
            uint64_t size;
            uint64_t mtime;
            M_GetInputMeta(path, &size, &mtime);
            is_current = size == meta[0] && mtime == meta[1];
            if (!is_current) {
                LOG_INFO("mod file changed: %s", path);
            }
            Memory_Free(path);
        }
        *p += length;
    }
    return is_current;
}

static char *M_PackPath(const uint64_t key)
{
    return String_Format(
        "%s/inject2/%016llx.pack", GamePath_Get(GAME_PATH_CACHE_DIR),
        (unsigned long long)key);
}

static void M_FreeMods(void)
{
    for (int32_t i = 0; m_Failures != nullptr && i < m_Failures->count; i++) {
        M_FAILURE *const failure = Vector_Get(m_Failures, i);
        Memory_FreePointer(&failure->id);
        Memory_FreePointer(&failure->reason);
    }
    if (m_Failures != nullptr) {
        Vector_Clear(m_Failures);
    }
    if (m_Mods == nullptr) {
        return;
    }
    for (int32_t i = 0; i < m_Mods->count; i++) {
        M_MOD *const mod = Vector_Get(m_Mods, i);
        Memory_FreePointer(&mod->id);
        Memory_FreePointer(&mod->level);
        Memory_FreePointer(&mod->requires);
        Memory_FreePointer(&mod->when);
    }
    Vector_Clear(m_Mods);
}

static bool M_ReadPack(const char *const path, const uint64_t fingerprint)
{
    char *data = nullptr;
    size_t size = 0;
    if (!FS_Exists(path) || !IS_OK(FS_Load(path, &data, &size))) {
        return false;
    }
    const uint8_t *p = (const uint8_t *)data;
    const uint8_t *const end = p + size;
    uint32_t head[2];
    uint64_t stored_print;
    uint32_t count;
    if (size < 16) {
        goto fail;
    }
    memcpy(head, p, 8);
    memcpy(&stored_print, p + 8, 8);
    p += 16;
    if (head[0] != M_MAGIC || head[1] != M_VERSION
        || stored_print != fingerprint || !M_ReadInputs(&p, end)
        || p + 4 > end) {
        goto fail;
    }
    memcpy(&count, p, 4);
    p += 4;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t fields[6];
        if (p + 24 > end) {
            goto fail;
        }
        memcpy(fields, p, 24);
        p += 24;
        const uint32_t id_len = fields[0];
        const uint32_t level_len = fields[3];
        const uint32_t requires_len = fields[4];
        const uint32_t when_len = fields[5];
        if (p + id_len + level_len + requires_len + when_len + fields[2]
            > end) {
            goto fail;
        }
        if (fields[1] == M_FAILED_TYPE) {
            M_FAILURE failure = {
                .id = Memory_Alloc(id_len + 1),
                .reason = Memory_Alloc(fields[2] + 1),
            };
            memcpy(failure.id, p, id_len);
            memcpy(
                failure.reason,
                p + id_len + level_len + requires_len + when_len, fields[2]);
            Vector_Add(m_Failures, &failure);
            p += id_len + level_len + requires_len + when_len + fields[2];
            continue;
        }
        M_MOD mod = {
            .id = Memory_Alloc(id_len + 1),
            .level = level_len > 0 ? Memory_Alloc(level_len + 1) : nullptr,
            .requires =
                requires_len > 0 ? Memory_Alloc(requires_len + 1) : nullptr,
            .when = when_len > 0 ? Memory_Alloc(when_len + 1) : nullptr,
        };
        memcpy(mod.id, p, id_len);
        p += id_len;
        if (level_len > 0) {
            memcpy(mod.level, p, level_len);
            p += level_len;
        }
        if (requires_len > 0) {
            memcpy(mod.requires, p, requires_len);
            p += requires_len;
        }
        if (when_len > 0) {
            memcpy(mod.when, p, when_len);
            p += when_len;
        }
        mod.entry = (INJECT2_ENTRY) {
            .file_type = (int32_t)fields[1],
            .data = p,
            .size = fields[2],
            .when = mod.when,
        };
        p += fields[2];
        Vector_Add(m_Mods, &mod);
    }
    m_PackData = (uint8_t *)data;
    return true;

fail:
    M_FreeMods();
    Memory_FreePointer(&data);
    return false;
}

static void M_BuildPack(const char *const path, const uint64_t fingerprint)
{
    const M_SOURCE *const sources = Vector_GetData(m_Sources);
    size_t total = 24;
    VECTOR *const payloads = Vector_Create(sizeof(INJECT2_PAYLOAD));
    VECTOR *const ids = Vector_Create(sizeof(char *));
    VECTOR *const inputs = Vector_Create(sizeof(char *));
    for (int32_t i = 0; i < m_Sources->count; i++) {
        INJECT2_PAYLOAD *compiled = nullptr;
        int32_t compiled_count = 0;
        char *error = nullptr;
        char *read = nullptr;
        const RESULT result = Inject2_CompileWithInputs(
            sources[i].dir, g_TRVersion, &compiled, &compiled_count, &error,
            &read);
        for (char *line = read; line != nullptr && *line != '\0';) {
            char *const end = strchr(line, '\n');
            char *const input = String_Format("%.*s", (int)(end - line), line);
            Vector_Add(inputs, &input);
            total += 20 + strlen(input);
            line = end + 1;
        }
        Memory_Free(read);
        if (!IS_OK(result)) {
            LOG_ERROR(
                "mod %s left out: %s", sources[i].id, error ? error : "?");
            if (error == nullptr) {
                error = Memory_DupStr("cannot compile");
            }
        }
        if (compiled_count == 0 && error != nullptr) {
            compiled = Memory_Alloc(sizeof(INJECT2_PAYLOAD));
            compiled[0] = (INJECT2_PAYLOAD) {
                .file_type = (int32_t)M_FAILED_TYPE,
                .data = (uint8_t *)error,
                .size = strlen(error),
            };
            compiled_count = 1;
            error = nullptr;
        }
        Memory_FreePointer(&error);
        for (int32_t j = 0; j < compiled_count; j++) {
            char *const id = compiled[j].level == nullptr
                ? Memory_DupStr(sources[i].id)
                : String_Format("%s@%s", sources[i].id, compiled[j].level);
            total += 24 + strlen(id) + compiled[j].size
                + (compiled[j].when != nullptr ? strlen(compiled[j].when) : 0)
                + (compiled[j].level != nullptr ? strlen(compiled[j].level) : 0)
                + (compiled[j].requires != nullptr
                       ? strlen(compiled[j].requires)
                       : 0);
            Vector_Add(payloads, &compiled[j]);
            Vector_Add(ids, &id);
        }
        // The payloads move to the vector; only the array is freed.
        Memory_Free(compiled);
    }

    m_PackData = Memory_Alloc(total);
    uint8_t *p = m_PackData;
    const uint32_t head[2] = { M_MAGIC, M_VERSION };
    const uint32_t count = (uint32_t)payloads->count;
    memcpy(p, head, 8);
    memcpy(p + 8, &fingerprint, 8);
    p += 16;
    const uint32_t input_count = (uint32_t)inputs->count;
    memcpy(p, &input_count, 4);
    p += 4;
    for (int32_t i = 0; i < inputs->count; i++) {
        char *const input = *(char **)Vector_Get(inputs, i);
        const uint32_t length = (uint32_t)strlen(input);
        uint64_t meta[2];
        M_GetInputMeta(input, &meta[0], &meta[1]);
        memcpy(p, &length, 4);
        memcpy(p + 4, meta, 16);
        memcpy(p + 20, input, length);
        p += 20 + length;
        Memory_Free(input);
    }
    Vector_Free(inputs);
    memcpy(p, &count, 4);
    p += 4;
    for (int32_t i = 0; i < payloads->count; i++) {
        INJECT2_PAYLOAD *const payload = Vector_Get(payloads, i);
        char *const id = *(char **)Vector_Get(ids, i);
        const uint32_t id_len = (uint32_t)strlen(id);
        const uint32_t level_len =
            payload->level != nullptr ? (uint32_t)strlen(payload->level) : 0;
        const uint32_t requires_len = payload->requires != nullptr
            ? (uint32_t)strlen(payload->requires)
            : 0;
        const uint32_t when_len =
            payload->when != nullptr ? (uint32_t)strlen(payload->when) : 0;
        const uint32_t fields[6] = {
            id_len,
            (uint32_t)payload->file_type,
            (uint32_t)payload->size,
            level_len,
            requires_len,
            when_len,
        };
        memcpy(p, fields, 24);
        p += 24;
        memcpy(p, id, id_len);
        p += id_len;
        if (level_len > 0) {
            memcpy(p, payload->level, level_len);
            p += level_len;
        }
        if (requires_len > 0) {
            memcpy(p, payload->requires, requires_len);
            p += requires_len;
        }
        if (when_len > 0) {
            memcpy(p, payload->when, when_len);
            p += when_len;
        }
        memcpy(p, payload->data, payload->size);
        if ((uint32_t)payload->file_type == M_FAILED_TYPE) {
            M_FAILURE failure = {
                .id = id,
                .reason = Memory_Alloc(payload->size + 1),
            };
            memcpy(failure.reason, payload->data, payload->size);
            Vector_Add(m_Failures, &failure);
            p += payload->size;
            Memory_FreePointer(&payload->data);
            continue;
        }
        M_MOD mod = {
            .id = id,
            .level = payload->level,
            .requires = payload->requires,
            .when = payload->when,
            .entry = {
                .file_type = payload->file_type,
                .data = p,
                .size = payload->size,
                .when = payload->when,
            },
        };
        p += payload->size;
        Vector_Add(m_Mods, &mod);
        // The id, level and requirements now belong to the mod.
        Memory_FreePointer(&payload->data);
    }
    Vector_Free(payloads);
    Vector_Free(ids);

    TRX_FILE *fp = nullptr;
    if (IS_OK(FS_EnsureParentDirectories(path))
        && IS_OK(File_OpenPath(path, FILE_OPEN_WRITE, &fp))) {
        File_WriteData(fp, m_PackData, total);
        File_Close(fp);
    } else {
        LOG_WARNING("cannot write the mod pack %s", path);
    }
}

static void M_FreeLoose(void)
{
    for (int32_t i = 0; m_Loose != nullptr && i < m_Loose->count; i++) {
        M_LOOSE *const loose = Vector_Get(m_Loose, i);
        Memory_FreePointer(&loose->payload.data);
        Memory_FreePointer(&loose->path);
    }
    if (m_Loose != nullptr) {
        Vector_Free(m_Loose);
        m_Loose = nullptr;
    }
}

static bool M_IsModPath(const char *const path)
{
    const size_t len = strlen(path);
    if (len > 4 && strcmp(path + len - 4, ".zip") == 0) {
        return true;
    }
    char *const manifest = String_Format("%s/mod.txt", path);
    const bool is_dir = FS_DirExists(path) && FS_Exists(manifest);
    Memory_Free(manifest);
    return is_dir;
}

// A mod named by path is cached on its own, keyed by the game, its path, size
// and time.
static char *M_LooseCachePath(const M_LOOSE *const loose)
{
    const uint64_t key = Hash_FNV1a64_UpdateString(
        Hash_FNV1a64_UpdateU32(Hash_FNV1a64_Init(), (uint32_t)g_TRVersion),
        loose->path);
    return String_Format(
        "%s/inject2/loose-%016llx.pack", GamePath_Get(GAME_PATH_CACHE_DIR),
        (unsigned long long)key);
}

static bool M_ReadLooseCache(M_LOOSE *const loose)
{
    char *const cache = M_LooseCachePath(loose);
    char *data = nullptr;
    size_t size = 0;
    bool ok = FS_Exists(cache) && IS_OK(FS_Load(cache, &data, &size));
    Memory_Free(cache);
    uint64_t head[3];
    int32_t file_type = -1;
    if (ok) {
        ok = size >= sizeof(head) + sizeof(file_type);
    }
    if (ok) {
        memcpy(head, data, sizeof(head));
        memcpy(&file_type, data + sizeof(head), sizeof(file_type));
        ok = head[0] == M_GetCompilerKey() && head[1] == loose->size
            && head[2] == loose->mtime;
    }
    if (ok) {
        const size_t offset = sizeof(head) + sizeof(file_type);
        loose->payload = (INJECT2_PAYLOAD) {
            .file_type = file_type,
            .data = Memory_Dup(data + offset, size - offset),
            .size = size - offset,
        };
    }
    Memory_FreePointer(&data);
    return ok;
}

static void M_WriteLooseCache(const M_LOOSE *const loose)
{
    char *const cache = M_LooseCachePath(loose);
    TRX_FILE *fp = nullptr;
    if (IS_OK(FS_EnsureParentDirectories(cache))
        && IS_OK(File_OpenPath(cache, FILE_OPEN_WRITE, &fp))) {
        const uint64_t head[3] = { M_GetCompilerKey(), loose->size,
                                   loose->mtime };
        File_WriteData(fp, head, sizeof(head));
        File_WriteData(
            fp, &loose->payload.file_type, sizeof(loose->payload.file_type));
        File_WriteData(fp, loose->payload.data, loose->payload.size);
        File_Close(fp);
    }
    Memory_Free(cache);
}

// Compiles a mod named by path, reusing the result while the file is
// unchanged, and returns its injection path.
static char *M_ResolveLoose(const char *const path)
{
    uint64_t size = 0;
    uint64_t mtime = 0;
    FS_GetMeta(path, &size, &mtime);
    if (m_Loose == nullptr) {
        m_Loose = Vector_Create(sizeof(M_LOOSE));
    }
    for (int32_t i = 0; i < m_Loose->count; i++) {
        M_LOOSE *const loose = Vector_Get(m_Loose, i);
        if (strcmp(loose->path, path) != 0) {
            continue;
        }
        if (loose->size == size && loose->mtime == mtime) {
            return String_Format("%s@%s", INJECT2_PATH_PREFIX, path);
        }
        Memory_FreePointer(&loose->payload.data);
        Memory_FreePointer(&loose->path);
        Vector_RemoveAt(m_Loose, i);
        break;
    }

    M_LOOSE loose = {
        .path = Memory_DupStr(path),
        .size = size,
        .mtime = mtime,
    };
    if (!M_ReadLooseCache(&loose)) {
        char *error = nullptr;
        INJECT2_PAYLOAD *compiled = nullptr;
        int32_t compiled_count = 0;
        bool found = false;
        if (!IS_OK(Inject2_Compile(
                path, g_TRVersion, &compiled, &compiled_count, &error))) {
            LOG_ERROR("mod %s left out: %s", path, error ? error : "?");
        }
        for (int32_t i = 0; i < compiled_count; i++) {
            if (compiled[i].level == nullptr && !found) {
                loose.payload = compiled[i];
                compiled[i].data = nullptr;
                found = true;
            }
        }
        Inject2_FreePayloads(compiled, compiled_count);
        Memory_FreePointer(&error);
        if (!found) {
            Memory_Free(loose.path);
            return nullptr;
        }
        M_WriteLooseCache(&loose);
    }
    loose.entry = (INJECT2_ENTRY) {
        .file_type = loose.payload.file_type,
        .data = loose.payload.data,
        .size = loose.payload.size,
    };
    Vector_Add(m_Loose, &loose);
    return String_Format("%s@%s", INJECT2_PATH_PREFIX, path);
}

__attribute__((destructor)) static void M_Destroy(void)
{
    Inject2_Pack_Shutdown();
    M_FreeLoose();
}

static int32_t M_GetTier(const M_MOD *const mod)
{
    const char *const at = strchr(mod->id, '@');
    const size_t len = at != nullptr ? (size_t)(at - mod->id) : strlen(mod->id);
    for (int32_t i = 0; m_Sources != nullptr && i < m_Sources->count; i++) {
        const M_SOURCE *const source = Vector_Get(m_Sources, i);
        if (strlen(source->id) == len
            && strncmp(source->id, mod->id, len) == 0) {
            return source->tier;
        }
    }
    return 0;
}

// Orders the shipped mods first, then the mods of the base game, then the
// mods of the game, and the mods of one folder by id.
static int M_CompareLoadOrder(const void *const a, const void *const b)
{
    const M_MOD *const mod_a = *(const M_MOD *const *)a;
    const M_MOD *const mod_b = *(const M_MOD *const *)b;
    const int32_t tier_a = M_GetTier(mod_a);
    const int32_t tier_b = M_GetTier(mod_b);
    if (tier_a != tier_b) {
        return tier_a < tier_b ? -1 : 1;
    }
    return strcmp(mod_a->id, mod_b->id);
}

void Inject2_Pack_Init(void)
{
    VECTOR *const dirs = GamePath_GetSearchDirs(GAME_DYNAMIC_PATH_MOD);
    uint64_t dirs_hash =
        Hash_FNV1a64_UpdateU32(Hash_FNV1a64_Init(), (uint32_t)g_TRVersion);
    for (int32_t i = 0; dirs != nullptr && i < dirs->count; i++) {
        dirs_hash =
            Hash_FNV1a64_UpdateString(dirs_hash, *(char **)Vector_Get(dirs, i));
    }
    char *const dirs_key =
        String_Format("%016llx", (unsigned long long)dirs_hash);
    if (m_DirsKey != nullptr && strcmp(m_DirsKey, dirs_key) == 0) {
        Memory_Free(dirs_key);
        goto cleanup;
    }

    Inject2_Pack_Shutdown();
    m_DirsKey = dirs_key;
    m_Sources = Vector_Create(sizeof(M_SOURCE));
    m_Mods = Vector_Create(sizeof(M_MOD));
    m_Failures = Vector_Create(sizeof(M_FAILURE));

    BENCHMARK benchmark = Benchmark_Start();
    if (dirs != nullptr) {
        M_Scan(dirs);
        qsort(
            Vector_GetData(m_Sources), (size_t)m_Sources->count,
            sizeof(M_SOURCE), M_CompareSources);
    }
    const uint64_t fingerprint = M_Fingerprint();
    Benchmark_Tick(&benchmark, "scanned");
    char *const path = M_PackPath(dirs_hash);
    if (!M_ReadPack(path, fingerprint)) {
        LOG_INFO("compiling %d mods into %s", m_Sources->count, path);
        M_BuildPack(path, fingerprint);
    }
    Memory_Free(path);
    Benchmark_End(&benchmark, "pack ready");

cleanup:
    for (int32_t i = 0; dirs != nullptr && i < dirs->count; i++) {
        Memory_Free(*(char **)Vector_Get(dirs, i));
    }
    if (dirs != nullptr) {
        Vector_Free(dirs);
    }
}

void Inject2_Pack_Shutdown(void)
{
    if (m_Sources != nullptr) {
        for (int32_t i = 0; i < m_Sources->count; i++) {
            M_SOURCE *const source = Vector_Get(m_Sources, i);
            Memory_FreePointer(&source->id);
            Memory_FreePointer(&source->dir);
        }
        Vector_Free(m_Sources);
        m_Sources = nullptr;
    }
    if (m_Mods != nullptr) {
        M_FreeMods();
        Vector_Free(m_Mods);
        m_Mods = nullptr;
    }
    if (m_Failures != nullptr) {
        Vector_Free(m_Failures);
        m_Failures = nullptr;
    }
    Memory_FreePointer(&m_PackData);
    Memory_FreePointer(&m_DirsKey);
}

char *Inject2_Pack_ResolveName(const char *const name)
{
    if (m_Mods == nullptr || name == nullptr) {
        return nullptr;
    }
    size_t len = strlen(name);
    if (len > 4 && strcmp(name + len - 4, ".bin") == 0) {
        len -= 4;
    }
    for (int32_t i = 0; i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        if (mod->level == nullptr && strlen(mod->id) == len
            && strncmp(mod->id, name, len) == 0) {
            return String_Format("%s%s", INJECT2_PATH_PREFIX, mod->id);
        }
    }
    return nullptr;
}

char *Inject2_Pack_DeferName(const char *const name)
{
    return String_Format("%s%s", M_DEFER_PREFIX, name);
}

char *Inject2_Pack_Resolve(const char *const path)
{
    if (path == nullptr) {
        return nullptr;
    }
    const size_t prefix = strlen(INJECT2_PATH_PREFIX);
    if (strncmp(path, INJECT2_PATH_PREFIX, prefix) == 0) {
        return Memory_DupStr(path);
    }

    const size_t defer = strlen(M_DEFER_PREFIX);
    if (strncmp(path, M_DEFER_PREFIX, defer) == 0) {
        return Inject2_Pack_ResolveName(path + defer);
    }

    const size_t len = strlen(path);
    if ((len > 4 && strcmp(path + len - 4, ".zip") == 0)
        || FS_DirExists(path)) {
        return M_ResolveLoose(path);
    }
    return Memory_DupStr(path);
}

VECTOR *Inject2_Pack_FindLevelMods(const char *const level_path)
{
    if (m_Mods == nullptr || level_path == nullptr) {
        return nullptr;
    }
    const char *const slash = strrchr(level_path, '/');
    const char *const file = slash != nullptr ? slash + 1 : level_path;
    VECTOR *found = nullptr;
    for (int32_t i = 0; i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        if (mod->level != nullptr && String_Equivalent(mod->level, file)) {
            if (found == nullptr) {
                found = Vector_Create(sizeof(const M_MOD *));
            }
            Vector_Add(found, &mod);
        }
    }
    if (found == nullptr) {
        return nullptr;
    }
    qsort(
        Vector_GetData(found), (size_t)found->count, sizeof(const M_MOD *),
        M_CompareLoadOrder);
    VECTOR *const paths = Vector_Create(sizeof(INJECT2_LEVEL_MOD));
    for (int32_t i = 0; i < found->count; i++) {
        const M_MOD *const mod = *(const M_MOD **)Vector_Get(found, i);
        const INJECT2_LEVEL_MOD level_mod = {
            .path = String_Format("%s%s", INJECT2_PATH_PREFIX, mod->id),
            .requires = mod->requires != nullptr ? Memory_DupStr(mod->requires)
                                                 : nullptr,
        };
        Vector_Add(paths, &level_mod);
    }
    Vector_Free(found);
    return paths;
}

const char *Inject2_Pack_GetRequires(const char *const mod_id)
{
    const size_t length = strlen(mod_id);
    for (int32_t i = 0; m_Mods != nullptr && i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        if (strncmp(mod->id, mod_id, length) == 0
            && (mod->id[length] == '\0' || mod->id[length] == '@')) {
            return mod->requires;
        }
    }
    return nullptr;
}

const char *Inject2_Pack_GetFailure(const char *const mod_id)
{
    for (int32_t i = 0; m_Failures != nullptr && i < m_Failures->count; i++) {
        const M_FAILURE *const failure = Vector_Get(m_Failures, i);
        if (strcmp(failure->id, mod_id) == 0) {
            return failure->reason;
        }
    }
    return nullptr;
}

const INJECT2_ENTRY *Inject2_Pack_Find(const char *const path)
{
    const size_t prefix = strlen(INJECT2_PATH_PREFIX);
    if (path == nullptr || strncmp(path, INJECT2_PATH_PREFIX, prefix) != 0) {
        return nullptr;
    }
    if (path[prefix] == '@') {
        for (int32_t i = 0; m_Loose != nullptr && i < m_Loose->count; i++) {
            const M_LOOSE *const loose = Vector_Get(m_Loose, i);
            if (strcmp(loose->path, path + prefix + 1) == 0) {
                return &loose->entry;
            }
        }
        return nullptr;
    }
    if (m_Mods == nullptr) {
        return nullptr;
    }
    for (int32_t i = 0; i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        if (strcmp(mod->id, path + prefix) == 0) {
            return &mod->entry;
        }
    }
    return nullptr;
}
