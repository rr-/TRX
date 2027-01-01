#include <trx/game/mods.h>

#include <trx/core/file.h>
#include <trx/core/filesystem.h>
#include <trx/core/log.h>
#include <trx/core/memory.h>
#include <trx/core/result.h>
#include <trx/core/strings.h>
#include <trx/core/vector.h>
#include <trx/game/game_strings/text.h>
#include <trx/game/paths.h>

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define M_MAX_ENGINES 4
#define M_MAX_ARGS 8
#define M_NOT_INSTALLED (-1)
#define M_FOR_OTHER_GAME (-2)

typedef struct {
    char *name;
    char *path;
    bool is_zip;
    int32_t order;
} M_ENTRY;

typedef struct {
    char *key;
    char *value;
} M_ARG;

// One line of mod.txt, such as game(tr1). The verb and the arguments point
// into buffer.
typedef struct {
    char *buffer;
    char *verb;
    int32_t arg_count;
    M_ARG args[M_MAX_ARGS];
} M_CALL;

// A mod that a mod needs.
typedef struct {
    char *id;
    // The position of the mod in m_Mods while it is installed, else
    // M_NOT_INSTALLED or M_FOR_OTHER_GAME.
    int32_t index;
} M_REQUIREMENT;

// What mod.txt says about its mod.
typedef struct {
    // A bit mask of the engine versions the mod is for, 0 for all.
    int32_t games;
    // The settings tab of the switch, or nullptr for the mods tab.
    char *tab;
    // The setting that the switch sits below, or nullptr.
    char *after;
    // The key that an older release saved the switch under, or nullptr.
    char *old_key;
    bool has_switch;
    bool has_setting_call;
    bool is_hidden;
    // The mods that this mod needs, as M_REQUIREMENT entries.
    VECTOR *requires;
} M_MANIFEST;

typedef struct {
    char *id;
    char *setting_key;
    // The folder or archive of the mod, to read its strings files from.
    M_ENTRY entry;
    M_MANIFEST manifest;
    bool enabled;
    // Why the mod does not load. With a missing mod, it says why that mod is
    // not there.
    GAME_MOD_REASON reason;
    // The id of the mod whose absence stops this mod, or nullptr. A hidden
    // mod passes on what it misses itself, so that the id names a mod the
    // player can see.
    const char *missing;
    // The mod alone, or nullptr while it is switched off.
    VFS *vfs;
} M_MOD;

static VECTOR *m_Mods = nullptr;
static VECTOR *m_MountOrder = nullptr;
static GAME_MODS_SETTINGS_FUNC m_SettingsFunc = nullptr;

// Returns the reason in English, as the log gives it.
static const char *M_DescribeReason(const GAME_MOD_REASON reason)
{
    switch (reason) {
    case GAME_MOD_REASON_NOT_INSTALLED:
        return "is not installed";
    case GAME_MOD_REASON_SWITCHED_OFF:
        return "is switched off";
    case GAME_MOD_REASON_LACKS_REQUIREMENT:
        return "does not apply either";
    case GAME_MOD_REASON_CYCLE:
        return "is in a cycle of requirements";
    case GAME_MOD_REASON_HIDDEN_WITH_SETTING:
        return "is hidden, but calls setting() in mod.txt";
    case GAME_MOD_REASON_MOUNT_FAILED:
        return "failed to mount";
    default:
        return "loads";
    }
}

static int M_CompareEntries(const void *const a, const void *const b)
{
    const M_ENTRY *const entry_a = a;
    const M_ENTRY *const entry_b = b;
    const int result = strcmp(entry_a->name, entry_b->name);
    return result != 0 ? result : entry_a->order - entry_b->order;
}

static void M_FreeEntries(VECTOR *const entries)
{
    for (int32_t i = 0; i < entries->count; i++) {
        M_ENTRY *const entry = Vector_Get(entries, i);
        Memory_Free(entry->name);
        Memory_Free(entry->path);
    }
    Vector_Free(entries);
}

// Collects the folders and the zip archives of a mods folder, in name order.
static void M_ListEntries(const char *const dir, VECTOR *const entries)
{
    FS_DIR *const handle = FS_OpenDirectory(dir);
    if (handle == nullptr) {
        return;
    }
    VECTOR *const found = Vector_Create(sizeof(M_ENTRY));
    const char *name;
    while ((name = FS_ReadDirectory(handle)) != nullptr) {
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
            continue;
        }
        char *const path = String_Format("%s/%s", dir, name);
        const bool is_dir = FS_DirExists(path);
        const bool is_zip = !is_dir && String_EndsWith(name, ".zip");
        if (!is_dir && !is_zip) {
            Memory_Free(path);
            continue;
        }
        M_ENTRY entry = {
            .name = is_zip
                ? String_Format("%.*s", (int)(strlen(name) - 4), name)
                : Memory_DupStr(name),
            .path = path,
            .is_zip = is_zip,
        };
        Vector_Add(found, &entry);
    }
    FS_CloseDirectory(handle);
    qsort(
        Vector_GetData(found), found->count, sizeof(M_ENTRY), M_CompareEntries);
    for (int32_t i = 0; i < found->count; i++) {
        Vector_Add(entries, Vector_Get(found, i));
    }
    Vector_Free(found);
}

static RESULT M_MountEntry(
    VFS *const vfs, const M_ENTRY *const entry, const int32_t priority)
{
    return entry->is_zip ? Vfs_MountZip(vfs, "", entry->path, priority)
                         : Vfs_MountDir(vfs, "", entry->path, priority);
}

static char *M_SkipSpace(char *c)
{
    while (*c != '\0' && isspace((unsigned char)*c)) {
        c++;
    }
    return c;
}

// Reads a quoted string or a bare word at *cursor and moves the cursor past
// it. Stores in *out_end the position at which the token is to be ended once
// the whole line has been read, because a bare word is followed directly by
// the delimiter that the caller still has to see. Returns nullptr if there is
// neither.
static char *M_ReadToken(char **const cursor, char **const out_end)
{
    char *c = *cursor;
    if (*c == '"') {
        char *const start = ++c;
        char *out = start;
        while (*c != '\0' && *c != '"') {
            if (*c == '\\' && c[1] != '\0') {
                c++;
            }
            *out++ = *c++;
        }
        if (*c != '"') {
            return nullptr;
        }
        *out_end = out;
        *cursor = c + 1;
        return start;
    }
    char *const start = c;
    while (isalnum((unsigned char)*c) || *c == '_' || *c == '-' || *c == '.') {
        c++;
    }
    if (c == start) {
        return nullptr;
    }
    *out_end = c;
    *cursor = c;
    return start;
}

// Parses one line into out. Returns false for a blank line, a comment, or a
// line that is not a call.
static bool M_ParseCall(
    const char *const line, const size_t length, M_CALL *const out)
{
    *out = (M_CALL) { .buffer = String_Format("%.*s", (int)length, line) };
    char *ends[M_MAX_ARGS * 2 + 1];
    int32_t end_count = 0;
    char *c = M_SkipSpace(out->buffer);
    if (*c == '\0' || *c == '#') {
        goto fail;
    }
    out->verb = c;
    while (isalnum((unsigned char)*c) || *c == '_') {
        c++;
    }
    ends[end_count++] = c;
    if (c == out->verb) {
        goto fail;
    }
    c = M_SkipSpace(c);
    if (*c != '(') {
        goto fail;
    }
    c = M_SkipSpace(c + 1);
    while (*c != ')') {
        if (out->arg_count == M_MAX_ARGS) {
            goto fail;
        }
        M_ARG *const arg = &out->args[out->arg_count++];
        arg->value = M_ReadToken(&c, &ends[end_count]);
        if (arg->value == nullptr) {
            goto fail;
        }
        end_count++;
        c = M_SkipSpace(c);
        if (*c == '=') {
            arg->key = arg->value;
            c = M_SkipSpace(c + 1);
            arg->value = M_ReadToken(&c, &ends[end_count]);
            if (arg->value == nullptr) {
                goto fail;
            }
            end_count++;
            c = M_SkipSpace(c);
        }
        if (*c == ',') {
            c = M_SkipSpace(c + 1);
        } else if (*c != ')') {
            goto fail;
        }
    }
    for (int32_t i = 0; i < end_count; i++) {
        *ends[i] = '\0';
    }
    return true;

fail:
    Memory_FreePointer(&out->buffer);
    return false;
}

// Returns the positional argument at index, or nullptr if there is none.
static const char *M_GetArg(const M_CALL *const call, const int32_t index)
{
    int32_t position = 0;
    for (int32_t i = 0; i < call->arg_count; i++) {
        if (call->args[i].key == nullptr && position++ == index) {
            return call->args[i].value;
        }
    }
    return nullptr;
}

// Returns the mod's name as the settings key takes it: lowercase letters,
// digits and underscores.
static char *M_MakeId(const char *const name)
{
    char *const id = Memory_DupStr(name);
    for (char *c = id; *c != '\0'; c++) {
        *c =
            isalnum((unsigned char)*c) ? (char)tolower((unsigned char)*c) : '_';
    }
    return id;
}

static void M_ApplyCall(const M_CALL *const call, M_MANIFEST *const manifest)
{
    if (strcmp(call->verb, "game") == 0) {
        const char *const name = M_GetArg(call, 0);
        if (name != nullptr && strlen(name) == 3 && strncmp(name, "tr", 2) == 0
            && name[2] >= '1' && name[2] <= '0' + M_MAX_ENGINES) {
            manifest->games |= 1 << (name[2] - '1');
        }
    } else if (strcmp(call->verb, "setting") == 0) {
        manifest->has_setting_call = true;
        for (int32_t i = 0; i < call->arg_count; i++) {
            const M_ARG *const arg = &call->args[i];
            if (arg->key == nullptr) {
                continue;
            }
            char **target = nullptr;
            if (strcmp(arg->key, "switch") == 0) {
                if (strcmp(arg->value, "no") == 0) {
                    manifest->has_switch = false;
                } else if (strcmp(arg->value, "yes") == 0) {
                    manifest->has_switch = true;
                }
            } else if (strcmp(arg->key, "tab") == 0) {
                target = &manifest->tab;
            } else if (strcmp(arg->key, "after") == 0) {
                target = &manifest->after;
            } else if (strcmp(arg->key, "old") == 0) {
                target = &manifest->old_key;
            }
            if (target != nullptr) {
                Memory_FreePointer(target);
                *target = Memory_DupStr(arg->value);
            }
        }
    } else if (strcmp(call->verb, "requires") == 0) {
        for (int32_t i = 0; i < call->arg_count; i++) {
            const char *const id = M_GetArg(call, i);
            if (id == nullptr) {
                continue;
            }
            const M_REQUIREMENT requirement = { .id = M_MakeId(id) };
            Vector_Add(manifest->requires, &requirement);
        }
    } else if (strcmp(call->verb, "hidden") == 0) {
        manifest->is_hidden = true;
    }
}

// Reads mod.txt, one call per line. A call that this build does not know is
// left out, so that a mod written for a later build still loads.
static M_MANIFEST M_ReadManifest(const char *const text)
{
    M_MANIFEST manifest = {
        .has_switch = true,
        .requires = Vector_Create(sizeof(M_REQUIREMENT)),
    };
    const char *line = text;
    while (*line != '\0') {
        const char *const eol = strchr(line, '\n');
        const size_t length =
            eol != nullptr ? (size_t)(eol - line) : strlen(line);
        M_CALL call;
        if (M_ParseCall(line, length, &call)) {
            M_ApplyCall(&call, &manifest);
            Memory_Free(call.buffer);
        }
        line += length + (eol != nullptr ? 1 : 0);
    }
    if (manifest.is_hidden) {
        manifest.has_switch = false;
    }
    return manifest;
}

static M_REQUIREMENT *M_GetRequirement(const M_MOD *const mod, const int32_t j)
{
    return Vector_Get(mod->manifest.requires, j);
}

static void M_FreeMod(M_MOD *const mod)
{
    Memory_Free(mod->id);
    Memory_Free(mod->setting_key);
    Memory_Free(mod->manifest.tab);
    Memory_Free(mod->manifest.after);
    Memory_Free(mod->manifest.old_key);
    for (int32_t i = 0; i < mod->manifest.requires->count; i++) {
        Memory_Free(M_GetRequirement(mod, i)->id);
    }
    Vector_Free(mod->manifest.requires);
    Memory_Free(mod->entry.name);
    Memory_Free(mod->entry.path);
    if (mod->vfs != nullptr) {
        Vfs_Destroy(mod->vfs);
    }
    Memory_Free(mod);
}

static M_MOD *M_GetMod(const int32_t index)
{
    return *(M_MOD **)Vector_Get(m_Mods, index);
}

static void M_FreeMods(void)
{
    for (int32_t i = 0; m_Mods != nullptr && i < m_Mods->count; i++) {
        M_FreeMod(M_GetMod(i));
    }
    if (m_Mods != nullptr) {
        Vector_Free(m_Mods);
        m_Mods = nullptr;
    }
    if (m_MountOrder != nullptr) {
        Vector_Free(m_MountOrder);
        m_MountOrder = nullptr;
    }
}

static char *M_DescribeGames(const int32_t mask)
{
    if (mask == 0) {
        return Memory_DupStr("all games");
    }
    char *result = Memory_DupStr("");
    for (int32_t i = 0; i < M_MAX_ENGINES; i++) {
        if ((mask & (1 << i)) != 0) {
            char *const next = String_Format(
                "%s%s%s%d", result, result[0] != '\0' ? ", " : "", "tr", i + 1);
            Memory_Free(result);
            result = next;
        }
    }
    return result;
}

// Mounts the entry in a scratch VFS to read mod.txt, whether the entry is a
// folder or a zip archive. Returns false if there is no mod.txt.
static bool M_ReadModText(const M_ENTRY *const entry, char **const out_text)
{
    VFS *const scratch = Vfs_Create();
    bool found = false;
    if (Result_Absorb(M_MountEntry(scratch, entry, 0))
        && Vfs_ExistsFrom(scratch, "mod.txt")) {
        TRX_FILE *file = nullptr;
        if (Result_Absorb(Vfs_OpenInMemoryFrom(scratch, "mod.txt", &file))) {
            const size_t size = File_Size(file);
            char *const text = Memory_Alloc(size + 1);
            File_ReadData(file, text, size);
            File_Close(file);
            *out_text = text;
            found = true;
        }
    }
    Vfs_Destroy(scratch);
    return found;
}

// Returns a field of the setting with key in one strings file of the mod,
// freed with Memory_Free, or nullptr if the file gives none.
static char *M_ReadSettingText(
    VFS *const vfs, const char *const path, const char *const key,
    const char *const field)
{
    TRX_FILE *file = nullptr;
    if (!Vfs_ExistsFrom(vfs, path)
        || !Result_Absorb(Vfs_OpenInMemoryFrom(vfs, path, &file))) {
        return nullptr;
    }
    const size_t size = File_Size(file);
    char *const data = Memory_Alloc(size + 1);
    File_ReadData(file, data, size);
    File_Close(file);
    char *const entry_key = String_Format("settings/%s/%s", key, field);
    char *const result = GS_Text_GetValue(data, size, entry_key);
    Memory_Free(entry_key);
    Memory_Free(data);
    return result;
}

// Returns a field of the switch of the mod in the language with the code
// lang, such as en-gb, freed with Memory_Free: from the strings file for that
// language, else for its base language, else from cfg/strings.txt. Reads the
// files of the mod itself, so that a mod that is switched off still has a
// name.
static char *M_ReadSwitchText(
    const M_MOD *const mod, const char *const lang, const char *const field)
{
    VFS *const scratch = Vfs_Create();
    char *result = nullptr;
    if (Result_Absorb(M_MountEntry(scratch, &mod->entry, 0))) {
        if (lang != nullptr) {
            char *const path = String_Format(MOUNT_CFG "/strings-%s.txt", lang);
            result = M_ReadSettingText(scratch, path, mod->setting_key, field);
            Memory_Free(path);
        }
        const size_t base_length = lang != nullptr ? strcspn(lang, "-_") : 0;
        if (result == nullptr && lang != nullptr && lang[base_length] != '\0') {
            char *const path = String_Format(
                MOUNT_CFG "/strings-%.*s.txt", (int)base_length, lang);
            result = M_ReadSettingText(scratch, path, mod->setting_key, field);
            Memory_Free(path);
        }
        if (result == nullptr) {
            result = M_ReadSettingText(
                scratch, MOUNT_CFG "/strings.txt", mod->setting_key, field);
        }
    }
    Vfs_Destroy(scratch);
    return result;
}

static int32_t M_FindMod(const char *const id)
{
    for (int32_t i = 0; i < m_Mods->count; i++) {
        if (strcmp(M_GetMod(i)->id, id) == 0) {
            return i;
        }
    }
    return M_NOT_INSTALLED;
}

static bool M_IsListed(const VECTOR *const ids, const char *const id)
{
    for (int32_t i = 0; i < ids->count; i++) {
        if (strcmp(*(char **)Vector_Get(ids, i), id) == 0) {
            return true;
        }
    }
    return false;
}

// Looks up the position of each required mod once, after every mod is known.
static void M_IndexRequirements(const VECTOR *const other_game_ids)
{
    for (int32_t i = 0; i < m_Mods->count; i++) {
        const M_MOD *const mod = M_GetMod(i);
        for (int32_t j = 0; j < mod->manifest.requires->count; j++) {
            M_REQUIREMENT *const requirement = M_GetRequirement(mod, j);
            requirement->index = M_FindMod(requirement->id);
            if (requirement->index == M_NOT_INSTALLED
                && M_IsListed(other_game_ids, requirement->id)) {
                requirement->index = M_FOR_OTHER_GAME;
            }
        }
    }
}

// Marks why the mod does not apply, from the first mod it needs that is of no
// use to it. A required mod that is only for another game is skipped, so that
// one mod can require mods of every game. The mods it needs come before it in
// the mount order, so their own marks are final.
static void M_MarkMissing(M_MOD *const mod, const bool *const switched_on)
{
    for (int32_t j = 0; j < mod->manifest.requires->count; j++) {
        const M_REQUIREMENT *const requirement = M_GetRequirement(mod, j);
        const int32_t index = requirement->index;
        if (index == M_FOR_OTHER_GAME) {
            continue;
        }
        const M_MOD *const needed = index >= 0 ? M_GetMod(index) : nullptr;
        if (needed != nullptr && needed->manifest.is_hidden
            && needed->missing != nullptr) {
            mod->missing = needed->missing;
            mod->reason = needed->reason;
            return;
        }
        const GAME_MOD_REASON reason = needed == nullptr
            ? GAME_MOD_REASON_NOT_INSTALLED
            : !switched_on[index]        ? GAME_MOD_REASON_SWITCHED_OFF
            : needed->missing != nullptr ? GAME_MOD_REASON_LACKS_REQUIREMENT
                                         : needed->reason;
        if (reason != GAME_MOD_REASON_NONE) {
            mod->missing = requirement->id;
            mod->reason = reason;
            return;
        }
    }
}

// Returns the position of the first installed mod that the mod needs and that
// is not placed yet, or M_NOT_INSTALLED.
static int32_t M_GetUnplacedRequirement(
    const int32_t index, const bool *const placed)
{
    const M_MOD *const mod = M_GetMod(index);
    for (int32_t j = 0; j < mod->manifest.requires->count; j++) {
        const int32_t needed = M_GetRequirement(mod, j)->index;
        if (needed >= 0 && !placed[needed]) {
            return needed;
        }
    }
    return M_NOT_INSTALLED;
}

// Returns a mod of a cycle of requirements, once every mod not placed needs
// another mod not placed. Following those requirements from the first mod not
// placed must then reach a mod twice, and that mod lies in a cycle.
static int32_t M_FindCycle(const bool *const placed, bool *const seen)
{
    memset(seen, 0, sizeof(bool) * m_Mods->count);
    int32_t index = 0;
    while (placed[index]) {
        index++;
    }
    while (!seen[index]) {
        seen[index] = true;
        index = M_GetUnplacedRequirement(index, placed);
    }
    return index;
}

// Orders the mods so that each mounts after the mods it requires, keeping the
// order of the others: each step places the first mod whose requirements are
// placed. Where no mod is ready, a mod of a cycle fails and counts as placed,
// so that the mods that require it follow it and report it as missing. A mod
// that requires itself is a cycle of one.
static void M_OrderByRequirements(void)
{
    const int32_t count = m_Mods->count;
    bool *const placed = Memory_Alloc(sizeof(bool) * MAX(count, 1));
    bool *const seen = Memory_Alloc(sizeof(bool) * MAX(count, 1));
    m_MountOrder = Vector_Create(sizeof(int32_t));
    while (m_MountOrder->count < count) {
        int32_t index = 0;
        while (index < count
               && (placed[index]
                   || M_GetUnplacedRequirement(index, placed)
                       != M_NOT_INSTALLED)) {
            index++;
        }
        if (index == count) {
            index = M_FindCycle(placed, seen);
            M_MOD *const mod = M_GetMod(index);
            if (mod->reason == GAME_MOD_REASON_NONE) {
                mod->reason = GAME_MOD_REASON_CYCLE;
            }
        }
        placed[index] = true;
        Vector_Add(m_MountOrder, &index);
    }
    Memory_Free(seen);
    Memory_Free(placed);
}

int32_t GameMods_Mount(
    VFS *const vfs, const char *const *const mods_dirs, const int32_t count,
    const int32_t engine_version, const int32_t first_priority)
{
    VECTOR *const entries = Vector_Create(sizeof(M_ENTRY));
    for (int32_t i = 0; i < count; i++) {
        VECTOR *const own = Vector_Create(sizeof(M_ENTRY));
        M_ListEntries(mods_dirs[i], own);
        for (int32_t j = 0; j < own->count; j++) {
            M_ENTRY *const entry = Vector_Get(own, j);
            entry->order = entries->count;
            Vector_Add(entries, entry);
        }
        Vector_Free(own);
    }
    qsort(
        Vector_GetData(entries), entries->count, sizeof(M_ENTRY),
        M_CompareEntries);

    M_FreeMods();
    m_Mods = Vector_Create(sizeof(M_MOD *));
    VECTOR *const mod_entries = Vector_Create(sizeof(M_ENTRY *));
    VECTOR *const other_game_ids = Vector_Create(sizeof(char *));
    for (int32_t i = 0; i < entries->count; i++) {
        M_ENTRY *const entry = Vector_Get(entries, i);
        char *text = nullptr;
        if (!M_ReadModText(entry, &text)) {
            LOG_WARNING("%s has no mod.txt, so it is not a mod", entry->path);
            continue;
        }
        M_MOD *const mod = Memory_Alloc(sizeof(M_MOD));
        mod->id = M_MakeId(entry->name);
        mod->entry = (M_ENTRY) {
            .name = Memory_DupStr(entry->name),
            .path = Memory_DupStr(entry->path),
            .is_zip = entry->is_zip,
        };
        mod->manifest = M_ReadManifest(text);
        Memory_Free(text);
        if (mod->manifest.is_hidden && mod->manifest.has_setting_call) {
            mod->reason = GAME_MOD_REASON_HIDDEN_WITH_SETTING;
        }
        if (mod->manifest.has_switch) {
            mod->setting_key = String_Format("mods.%s.enabled", mod->id);
        }
        const int32_t games = mod->manifest.games;
        if (games != 0 && (games & (1 << (engine_version - 1))) == 0) {
            char *const described = M_DescribeGames(games);
            LOG_INFO("Mod %s is for %s only", entry->name, described);
            Memory_Free(described);
            char *const id = Memory_DupStr(mod->id);
            Vector_Add(other_game_ids, &id);
            M_FreeMod(mod);
            continue;
        }
        const int32_t same = M_FindMod(mod->id);
        if (same != M_NOT_INSTALLED) {
            M_MOD **const same_mod = Vector_Get(m_Mods, same);
            M_ENTRY **const same_entry = Vector_Get(mod_entries, same);
            const bool wins = entry->order > (*same_entry)->order;
            const M_ENTRY *const kept = wins ? entry : *same_entry;
            const M_ENTRY *const dropped = wins ? *same_entry : entry;
            LOG_WARNING(
                "Mod %s (%s) has the id of mod %s (%s), so only %s applies",
                dropped->name, dropped->path, kept->name, kept->path,
                kept->path);
            if (!wins) {
                M_FreeMod(mod);
                continue;
            }
            M_FreeMod(*same_mod);
            Vector_RemoveAt(m_Mods, same);
            Vector_RemoveAt(mod_entries, same);
        }
        Vector_Add(m_Mods, &mod);
        Vector_Add(mod_entries, &entry);
    }
    M_IndexRequirements(other_game_ids);
    for (int32_t i = 0; i < other_game_ids->count; i++) {
        char *const id = *(char **)Vector_Get(other_game_ids, i);
        const int32_t same = M_FindMod(id);
        if (same != M_NOT_INSTALLED) {
            const M_ENTRY *const kept = &M_GetMod(same)->entry;
            LOG_INFO(
                "Mod %s (%s) has the id of a mod for another game, which is "
                "skipped",
                kept->name, kept->path);
        }
        Memory_Free(id);
    }
    Vector_Free(other_game_ids);
    M_OrderByRequirements();

    GAME_MOD_SETTING *const values = Memory_Alloc(
        sizeof(GAME_MOD_SETTING) * (m_Mods->count > 0 ? m_Mods->count : 1));
    int32_t value_count = 0;
    for (int32_t i = 0; i < m_Mods->count; i++) {
        const M_MOD *const mod = M_GetMod(i);
        if (mod->setting_key != nullptr) {
            values[value_count++] = (GAME_MOD_SETTING) {
                .key = mod->setting_key,
                .old_key = mod->manifest.old_key,
                .value = true,
            };
        }
    }
    if (m_SettingsFunc != nullptr && value_count > 0) {
        m_SettingsFunc(values, value_count);
    }

    bool *const switched_on =
        Memory_Alloc(sizeof(bool) * (m_Mods->count > 0 ? m_Mods->count : 1));
    int32_t value_index = 0;
    for (int32_t i = 0; i < m_Mods->count; i++) {
        switched_on[i] =
            M_GetMod(i)->setting_key == nullptr || values[value_index++].value;
    }

    int32_t mounted = 0;
    for (int32_t n = 0; n < m_MountOrder->count; n++) {
        const int32_t i = *(int32_t *)Vector_Get(m_MountOrder, n);
        M_MOD *const mod = M_GetMod(i);
        const M_ENTRY *const entry = *(M_ENTRY **)Vector_Get(mod_entries, i);
        if (!switched_on[i]) {
            LOG_INFO("Mod %s is switched off in the settings", entry->name);
            continue;
        }
        if (mod->reason != GAME_MOD_REASON_NONE) {
            LOG_WARNING(
                "Mod %s %s, so it does not load", entry->name,
                M_DescribeReason(mod->reason));
            continue;
        }
        M_MarkMissing(mod, switched_on);
        if (mod->missing != nullptr) {
            LOG_WARNING(
                "Mod %s needs the mod %s, which %s, so it does not apply",
                entry->name, mod->missing, M_DescribeReason(mod->reason));
            continue;
        }
        if (Result_Absorb(M_MountEntry(vfs, entry, first_priority + mounted))) {
            char *const described = M_DescribeGames(mod->manifest.games);
            LOG_INFO(
                "Mod %s (%s) applies to %s", entry->name, entry->path,
                described);
            Memory_Free(described);
            mod->enabled = true;
            mod->vfs = Vfs_Create();
            if (!Result_Absorb(M_MountEntry(mod->vfs, entry, 0))) {
                Vfs_Destroy(mod->vfs);
                mod->vfs = nullptr;
            }
            mounted++;
        } else {
            LOG_WARNING(
                "Mod %s (%s) failed to mount", entry->name, entry->path);
            mod->reason = GAME_MOD_REASON_MOUNT_FAILED;
        }
    }
    Memory_Free(switched_on);
    Memory_Free(values);
    Vector_Free(mod_entries);
    M_FreeEntries(entries);
    return mounted;
}

void GameMods_SetSettingsFunc(const GAME_MODS_SETTINGS_FUNC func)
{
    m_SettingsFunc = func;
}

int32_t GameMods_GetCount(void)
{
    return m_Mods != nullptr ? m_Mods->count : 0;
}

int32_t GameMods_GetMountIndex(const int32_t order)
{
    if (m_MountOrder == nullptr || order < 0 || order >= m_MountOrder->count) {
        return -1;
    }
    return *(int32_t *)Vector_Get(m_MountOrder, order);
}

int32_t GameMods_FindById(const char *const id)
{
    return m_Mods != nullptr ? M_FindMod(id) : M_NOT_INSTALLED;
}

const char *GameMods_GetId(const int32_t index)
{
    const M_MOD *const mod = M_GetMod(index);
    return mod->id;
}

const char *GameMods_GetSettingKey(const int32_t index)
{
    const M_MOD *const mod = M_GetMod(index);
    return mod->setting_key;
}

bool GameMods_HasSwitch(const int32_t index)
{
    const M_MOD *const mod = M_GetMod(index);
    return mod->manifest.has_switch;
}

const char *GameMods_GetTab(const int32_t index)
{
    const M_MOD *const mod = M_GetMod(index);
    return mod->manifest.tab != nullptr ? mod->manifest.tab : "gameplay_mods";
}

const char *GameMods_GetAfter(const int32_t index)
{
    const M_MOD *const mod = M_GetMod(index);
    return mod->manifest.after;
}

bool GameMods_IsHidden(const int32_t index)
{
    return M_GetMod(index)->manifest.is_hidden;
}

const char *GameMods_GetMissing(const int32_t index)
{
    return M_GetMod(index)->missing;
}

GAME_MOD_REASON GameMods_GetMissingReason(const int32_t index)
{
    const M_MOD *const mod = M_GetMod(index);
    return mod->missing != nullptr ? mod->reason : GAME_MOD_REASON_NONE;
}

bool GameMods_IsEnabled(const int32_t index)
{
    const M_MOD *const mod = M_GetMod(index);
    return mod->enabled;
}

VFS *GameMods_GetVfs(const int32_t index)
{
    const M_MOD *const mod = M_GetMod(index);
    return mod->vfs;
}

char *GameMods_GetName(const int32_t index, const char *const lang)
{
    const M_MOD *const mod = M_GetMod(index);
    char *const name = M_ReadSwitchText(mod, lang, "title");
    return name != nullptr ? name : Memory_DupStr(mod->id);
}

char *GameMods_GetDescription(const int32_t index, const char *const lang)
{
    const M_MOD *const mod = M_GetMod(index);
    return M_ReadSwitchText(mod, lang, "description");
}

void GameMods_Shutdown(void)
{
    M_FreeMods();
}
