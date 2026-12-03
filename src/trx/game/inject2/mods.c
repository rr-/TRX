#include <trx/game/inject2/mods.h>

#include <trx/config/common.h>
#include <trx/config/registry.h>
#include <trx/core/dynamic_enum.h>
#include <trx/core/filesystem.h>
#include <trx/core/hash.h>
#include <trx/core/log.h>
#include <trx/core/memory.h>
#include <trx/core/strings.h>
#include <trx/core/vector.h>
#include <trx/game/inject2/manifest.h>
#include <trx/game/inject2/pack.h>
#include <trx/game/inject2/zip.h>
#include <trx/game/items.h>
#include <trx/game/level/identity.h>
#include <trx/game/objects/names.h>
#include <trx/game/paths.h>
#include <trx/game/rooms.h>
#include <trx/game/savegame.h>
#include <trx/gl/hooks.h>
#include <trx/version.h>

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M_MANIFEST_NAME "mod.txt"

typedef struct {
    char *id;
    // The folder or the .zip file of the mod.
    char *path;
    bool is_zip;
    // The place of the folder of the mod in the load order: 0 for the mods
    // that come with TRX, then higher for the folders that load later.
    int32_t tier;
    // The gates of the manifest, or nullptr.
    char *gates;
    // Why the mod cannot load, or nullptr.
    char *error;
    char *parse_error;
    char *failure;
    INJECT2_MOD_STATE state;
    char *reason;
    INJECT2_MOD_STATE level_state;
    char *level_reason;
    VECTOR *warned; // char *
    // The paths of the shader files that the game dropped, and why.
    VECTOR *failed_shaders; // char *
    char *shader_failure;
    uint64_t size;
    uint64_t mtime;
    MOD_MANIFEST manifest;
} M_MOD;

typedef struct {
    const char *path;
    bool is_zip;
} M_SOURCE;

static VECTOR *m_Mods = nullptr; // M_MOD
static char *m_DirsKey = nullptr;
static VECTOR *m_OptionRows = nullptr; // INJECT2_OPTION_ROW
static VECTOR *m_Statuses = nullptr; // INJECT2_MOD_STATUS
static VECTOR *m_Scripts = nullptr; // INJECT2_MOD_SCRIPT
static VECTOR *m_Shaders = nullptr; // INJECT2_MOD_SHADER

static void M_SetReason(char **const reason, const char *const fmt, ...)
{
    Memory_FreePointer(reason);
    if (fmt == nullptr) {
        return;
    }
    va_list va;
    va_start(va, fmt);
    char text[512];
    vsnprintf(text, sizeof(text), fmt, va);
    va_end(va);
    *reason = Memory_DupStr(text);
}

static RESULT M_ReadInclude(
    void *const user, const char *const name, char **const text)
{
    const M_SOURCE *const source = user;
    char *data = nullptr;
    size_t size = 0;
    if (strstr(name, "..") != nullptr) {
        return ERR;
    }
    if (source->is_zip) {
        char *zip_data = nullptr;
        size_t zip_size = 0;
        ZIP *zip = nullptr;
        if (!IS_OK(FS_Load(source->path, &zip_data, &zip_size))
            || !IS_OK(Zip_OpenMemory(zip_data, zip_size, &zip))) {
            return ERR;
        }
        const bool ok =
            Zip_Exists(zip, name) && IS_OK(Zip_Read(zip, name, &data, &size));
        Zip_Close(zip);
        if (!ok) {
            return ERR;
        }
    } else {
        char *const file = String_Format("%s/%s", source->path, name);
        const bool ok = IS_OK(FS_Load(file, &data, &size));
        Memory_Free(file);
        if (!ok) {
            return ERR;
        }
    }
    *text = Memory_Alloc(size + 1);
    memcpy(*text, data, size);
    Memory_Free(data);
    return OK;
}

static char *M_ReadFromZip(const char *const path)
{
    char *data = nullptr;
    size_t size = 0;
    if (!IS_OK(FS_Load(path, &data, &size))) {
        return nullptr;
    }
    ZIP *zip = nullptr;
    if (!IS_OK(Zip_OpenMemory(data, size, &zip))) {
        return nullptr;
    }
    char *text = nullptr;
    size_t text_size = 0;
    if (Zip_Exists(zip, M_MANIFEST_NAME)
        && IS_OK(Zip_Read(zip, M_MANIFEST_NAME, &text, &text_size))) {
        char *const terminated = Memory_Alloc(text_size + 1);
        memcpy(terminated, text, text_size);
        Memory_FreePointer(&text);
        text = terminated;
    }
    Zip_Close(zip);
    return text;
}

static char *M_ReadManifest(const char *const path, const bool is_zip)
{
    if (is_zip) {
        return M_ReadFromZip(path);
    }
    char *const manifest = String_Format("%s/%s", path, M_MANIFEST_NAME);
    char *text = nullptr;
    size_t size = 0;
    if (FS_Exists(manifest) && IS_OK(FS_Load(manifest, &text, &size))) {
        char *const terminated = Memory_Alloc(size + 1);
        memcpy(terminated, text, size);
        Memory_FreePointer(&text);
        text = terminated;
    }
    Memory_Free(manifest);
    return text;
}

static void M_AddMod(
    const char *const root, const char *const name, const int32_t tier)
{
    const size_t len = strlen(name);
    const bool is_zip = len > 4 && strcmp(name + len - 4, ".zip") == 0;
    char *const id = is_zip ? String_Format("%.*s", (int)(len - 4), name)
                            : Memory_DupStr(name);
    char *const path = String_Format("%s/%s", root, name);

    for (int32_t i = 0; i < m_Mods->count; i++) {
        if (strcmp(((M_MOD *)Vector_Get(m_Mods, i))->id, id) == 0) {
            goto done;
        }
    }
    if (!is_zip && !FS_DirExists(path)) {
        goto done;
    }

    char *const text = M_ReadManifest(path, is_zip);
    if (text == nullptr) {
        goto done;
    }
    char *const label = String_Format("%s/%s", id, M_MANIFEST_NAME);
    M_MOD mod = {
        .id = Memory_DupStr(id),
        .path = Memory_DupStr(path),
        .is_zip = is_zip,
        .tier = tier,
    };
    char *const source = is_zip ? Memory_DupStr(path)
                                : String_Format("%s/%s", path, M_MANIFEST_NAME);
    FS_GetMeta(source, &mod.size, &mod.mtime);
    Memory_Free(source);
    M_SOURCE source_info = { .path = path, .is_zip = is_zip };
    const RESULT parsed = Mod_Manifest_ParseWithIncludes(
        text, label, M_ReadInclude, &source_info, g_TRVersion, &mod.manifest);
    if (IS_OK(parsed)) {
        mod.gates = Mod_Manifest_GetGates(&mod.manifest);
    } else {
        mod.parse_error = Memory_DupStr(parsed.msg);
        IGNORE(parsed);
    }
    Vector_Add(m_Mods, &mod);
    Memory_Free(label);
    Memory_Free(text);

done:
    Memory_Free(path);
    Memory_Free(id);
}

static void M_Discover(void)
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
    } else {
        if (m_Mods != nullptr) {
            for (int32_t i = 0; i < m_Mods->count; i++) {
                M_MOD *const mod = Vector_Get(m_Mods, i);
                Memory_FreePointer(&mod->id);
                Memory_FreePointer(&mod->path);
                Memory_FreePointer(&mod->failure);
                Memory_FreePointer(&mod->gates);
                Memory_FreePointer(&mod->error);
                Memory_FreePointer(&mod->parse_error);
                Memory_FreePointer(&mod->reason);
                Memory_FreePointer(&mod->level_reason);
                for (int32_t j = 0;
                     mod->warned != nullptr && j < mod->warned->count; j++) {
                    Memory_Free(*(char **)Vector_Get(mod->warned, j));
                }
                if (mod->warned != nullptr) {
                    Vector_Free(mod->warned);
                }
                for (int32_t j = 0; mod->failed_shaders != nullptr
                     && j < mod->failed_shaders->count;
                     j++) {
                    Memory_Free(*(char **)Vector_Get(mod->failed_shaders, j));
                }
                if (mod->failed_shaders != nullptr) {
                    Vector_Free(mod->failed_shaders);
                }
                Memory_FreePointer(&mod->shader_failure);
                Mod_Manifest_Free(&mod->manifest);
            }
            Vector_Free(m_Mods);
        }
        Memory_FreePointer(&m_DirsKey);
        m_DirsKey = dirs_key;
        m_Mods = Vector_Create(sizeof(M_MOD));

        for (int32_t d = 0; dirs != nullptr && d < dirs->count; d++) {
            const char *const root = *(char **)Vector_Get(dirs, d);
            FS_DIR *const handle = FS_OpenDirectory(root);
            if (handle == nullptr) {
                continue;
            }
            const char *name;
            while ((name = FS_ReadDirectory(handle)) != nullptr) {
                if (name[0] != '.') {
                    M_AddMod(root, name, dirs->count - 1 - d);
                }
            }
            FS_CloseDirectory(handle);
        }
    }

    for (int32_t i = 0; dirs != nullptr && i < dirs->count; i++) {
        Memory_Free(*(char **)Vector_Get(dirs, i));
    }
    if (dirs != nullptr) {
        Vector_Free(dirs);
    }
}

static bool M_IsOptionOn(const char *const name)
{
    const CONFIG_OPTION *const option = Config_FindOption(name);
    return option != nullptr && option->value.type == TVT_BOOL
        && option->value.as_bool;
}

static bool M_IsEnumOption(const CONFIG_OPTION *const option)
{
    return option->value.type == TVT_ENUM
        || option->value.type == TVT_DYNAMIC_ENUM;
}

static bool M_DoesGateHold(const char *const name, const char *const value)
{
    if (value == nullptr) {
        return M_IsOptionOn(name);
    }
    const CONFIG_OPTION *const option = Config_FindOption(name);
    TRX_VALUE parsed;
    return option != nullptr && M_IsEnumOption(option)
        && Value_Parse(
               option->value.type, Config_Option_GetEnumKey(option), value,
               &parsed)
        && Value_Equal(&option->value, &parsed);
}

static bool M_IsEnabled(const M_MOD *const mod, const MOD_CALL *const call)
{
    char *const gates = Mod_Call_GetGates(call, nullptr);
    const bool holds = Mod_Gates_AllHold(gates, M_DoesGateHold);
    Memory_Free(gates);
    return holds;
}

static bool M_IsModEnabled(const M_MOD *const mod)
{
    return Mod_Gates_AllHold(mod->gates, M_DoesGateHold);
}

static int64_t M_GetInt(
    const MOD_CALL *const call, const char *const name, const int64_t fallback)
{
    const MOD_ARG *const arg = Mod_Call_Get(call, name);
    return arg != nullptr ? arg->number : fallback;
}

static void M_CreateItem(const M_MOD *const mod, const MOD_CALL *const call)
{
    const char *const type = Mod_Call_Get(call, "object")->text;
    const char *const name = Mod_Call_Get(call, "name")->text;
    const OBJECT_ID object_id = Object_IdFromKey(type);
    if (object_id == NO_OBJECT) {
        LOG_WARNING(
            "%s:%d:%d: \"%s\" names no object of tr%d", call->file, call->line,
            call->column, type, g_TRVersion);
        return;
    }
    if (Item_GetByName(name) != nullptr) {
        LOG_WARNING(
            "%s:%d:%d: an item is already named \"%s\"", call->file, call->line,
            call->column, name);
        return;
    }
    if (Item_GetLevelCount() == MAX_ITEMS) {
        LOG_WARNING("Cannot add more than %d items", MAX_ITEMS);
        return;
    }

    const int16_t item_num = Item_Create();
    ITEM *const item = Item_Get(item_num);
    item->object_id = object_id;
    item->room_num = (int16_t)M_GetInt(call, "room", NO_ROOM);
    if (Room_Get(item->room_num) == nullptr) {
        LOG_WARNING(
            "%s:%d:%d: the level has no room %d", call->file, call->line,
            call->column, item->room_num);
        item->room_num = NO_ROOM;
    }
    item->pos.x = (int32_t)M_GetInt(call, "x", 0);
    item->pos.y = (int32_t)M_GetInt(call, "y", 0);
    item->pos.z = (int32_t)M_GetInt(call, "z", 0);
    item->rot.y = (int16_t)M_GetInt(call, "angle", 0);
    item->shade.value_1 = (int16_t)M_GetInt(call, "shade", -1);
    if (g_TRVersion >= 2) {
        item->shade.value_2 = item->shade.value_1;
    }
    item->init_flags = (uint16_t)M_GetInt(call, "flags", 0);
    Item_SetName(item_num, name);
}

static void M_Trigger(const M_MOD *const mod, const MOD_CALL *const call)
{
    const char *const name = Mod_Call_Get(call, "item")->text;
    const ITEM *const target = Item_GetByName(name);
    if (target == nullptr) {
        LOG_WARNING(
            "%s:%d:%d: no item is named \"%s\"", call->file, call->line,
            call->column, name);
        return;
    }

    const int16_t room_num = (int16_t)M_GetInt(call, "room", NO_ROOM);
    const int32_t x = (int32_t)M_GetInt(call, "x", 0);
    const int32_t z = (int32_t)M_GetInt(call, "z", 0);
    const ROOM *const room = Room_Get(room_num);
    if (room == nullptr || x < 0 || z < 0 || x >= room->size.x
        || z >= room->size.z) {
        LOG_WARNING(
            "%s:%d:%d: the level has no sector %d,%d in room %d", call->file,
            call->line, call->column, x, z, room_num);
        return;
    }

    const int32_t mask = (int32_t)M_GetInt(call, "mask", 0x1F);
    const int32_t timer = (int32_t)M_GetInt(call, "timer", 0);
    const bool one_shot = M_GetInt(call, "one_shot", 0) != 0;

    // A trigger entry of the floor data: the function word, the setup word and
    // one item command that ends the list.
    int16_t data[3] = {
        (int16_t)(0x8000 | (TT_TRIGGER << 8) | FT_TRIGGER),
        (int16_t)((mask << 9) | (one_shot ? 0x100 : 0) | (timer & 0xFF)),
        (int16_t)(0x8000 | (TO_ITEM << 10) | Item_GetIndex(target)),
    };
    Room_AddSectorTrigger(Room_GetUnitSector(room, x, z), data);
}

static const char *M_BaseName(const char *const path)
{
    const char *const slash = strrchr(path, '/');
    return slash != nullptr ? slash + 1 : path;
}

static void M_SetLevelState(
    M_MOD *const mod, const INJECT2_MOD_STATE state, const char *const reason)
{
    mod->level_state = state;
    M_SetReason(&mod->level_reason, reason != nullptr ? "%s" : nullptr, reason);
}

static void M_WarnSkipped(
    M_MOD *const mod, const char *const file_name, const char *const reason)
{
    if (mod->warned == nullptr) {
        mod->warned = Vector_Create(sizeof(char *));
    }
    for (int32_t i = 0; i < mod->warned->count; i++) {
        if (String_Equivalent(
                *(char **)Vector_Get(mod->warned, i), file_name)) {
            return;
        }
    }
    char *const copy = Memory_DupStr(file_name);
    Vector_Add(mod->warned, &copy);
    LOG_WARNING("mod %s skipped: %s", mod->id, reason);
}

static void M_SetSectionState(
    M_MOD *const mod, const char *const file_name, const uint64_t hash)
{
    const MOD_CALL *cause = nullptr;
    const MOD_SECTION_MATCH match =
        Mod_Manifest_MatchLevel(&mod->manifest, file_name, hash, &cause);
    char reason[512];
    if (match == MOD_SECTION_SKIPPED) {
        snprintf(
            reason, sizeof(reason),
            "%s:%d:%d: %s changed: its structure hash is %016llx, and the "
            "mod has %016llx",
            cause->file, cause->line, cause->column, file_name,
            (unsigned long long)hash,
            (unsigned long long)Mod_Call_Get(cause, "hash")->number);
        M_SetLevelState(mod, INJECT2_MOD_SKIPPED, reason);
        M_WarnSkipped(mod, file_name, reason);
    } else if (match == MOD_SECTION_DISABLED) {
        snprintf(
            reason, sizeof(reason), "%s:%d:%d: %s: %s", cause->file,
            cause->line, cause->column, file_name,
            Mod_Call_Get(cause, "reason")->text);
        M_SetLevelState(mod, INJECT2_MOD_DISABLED, reason);
    }
}

static void M_ApplyMod(
    M_MOD *const mod, const GF_LEVEL *const level, const uint64_t hash,
    const bool can_create_items)
{
    M_SetLevelState(mod, INJECT2_MOD_LOADED, nullptr);
    if (mod->error != nullptr || !M_IsModEnabled(mod)) {
        return;
    }
    if (Mod_Manifest_FindDisabled(
            &mod->manifest, 0, Mod_Manifest_GetFirstLevel(&mod->manifest))
        != nullptr) {
        return;
    }
    if (level->path != nullptr) {
        M_SetSectionState(mod, M_BaseName(level->path), hash);
    }
    bool applies = true;
    const MOD_CALL *disabled = nullptr;
    for (int32_t i = 0; i < mod->manifest.count; i++) {
        const MOD_CALL *const call = &mod->manifest.calls[i];
        switch (call->verb) {
        case MOD_VERB_LEVEL: {
            const char *const file = Mod_Call_Get(call, "file")->text;
            const MOD_ARG *const hash_arg = Mod_Call_Get(call, "hash");
            // Consecutive headers are alternatives.
            if (i == 0 || mod->manifest.calls[i - 1].verb != MOD_VERB_LEVEL) {
                applies = false;
                disabled = Mod_Manifest_FindDisabled(
                    &mod->manifest, i,
                    Mod_Manifest_GetSectionEnd(&mod->manifest, i));
            }
            const uint64_t expected =
                hash_arg != nullptr ? (uint64_t)hash_arg->number : hash;
            const bool found = level->path != nullptr
                && String_Equivalent(file, M_BaseName(level->path));
            applies |= found && expected == hash && disabled == nullptr;
            break;
        }
        case MOD_VERB_CREATE_ITEM:
            if (!applies || !M_IsEnabled(mod, call)) {
                break;
            }
            if (can_create_items) {
                M_CreateItem(mod, call);
            } else {
                LOG_INFO(
                    "%s:%d:%d: not creating an item for a legacy "
                    "savegame",
                    call->file, call->line, call->column);
            }
            break;
        case MOD_VERB_TRIGGER:
            if (applies && M_IsEnabled(mod, call)
                && (can_create_items
                    || Item_GetByName(Mod_Call_Get(call, "item")->text)
                        != nullptr)) {
                M_Trigger(mod, call);
            }
            break;
        default:
            break;
        }
    }
}

static TRX_VALUE M_GetDefault(const MOD_CALL *const call)
{
    const char *const type = Mod_Call_Get(call, "type")->text;
    const MOD_ARG *const fallback = Mod_Call_Get(call, "default");
    if (strcmp(type, "int") == 0) {
        return (TRX_VALUE) { .type = TVT_S32, .as_int = fallback->number };
    }
    if (strcmp(type, "enum") == 0) {
        return (TRX_VALUE) {
            .type = TVT_DYNAMIC_ENUM,
            .as_str = fallback->text,
        };
    }
    return (TRX_VALUE) {
        .type = TVT_BOOL,
        .as_bool = strcmp(fallback->text, "true") == 0,
    };
}

static void M_AddValue(
    const CONFIG_OPTION *const option, const char *const value,
    const bool is_enabled)
{
    const void *const token = Config_Option_GetEnumKey(option);
    if (value == nullptr || DynamicEnum_IsValidValue(token, value)) {
        return;
    }
    char *const label =
        String_Format("settings/%s/values/%s", option->name, value);
    DynamicEnum_AddValue(token, value, label);
    DynamicEnum_SetValueEnabled(token, value, is_enabled);
    Memory_Free(label);
}

static void M_SeedValues(
    const CONFIG_OPTION *const option, const char *const values)
{
    DynamicEnum_ResetValues(Config_Option_GetEnumKey(option));
    char *const list = Memory_DupStr(values);
    for (char *at = list; at != nullptr;) {
        char *const end = strchr(at, '\n');
        if (end != nullptr) {
            *end = '\0';
        }
        M_AddValue(option, at, true);
        at = end != nullptr ? end + 1 : nullptr;
    }
    Memory_Free(list);
    M_AddValue(option, option->value.as_str, false);
    M_AddValue(option, Config_Option_GetBaseValue(option)->as_str, false);
}

static void M_DeclareOption(const M_MOD *const mod, const MOD_CALL *const call)
{
    const char *const key = Mod_Call_Get(call, "key")->text;
    if (Config_FindOption(key) != nullptr) {
        return;
    }

    const MOD_ARG *const min = Mod_Call_Get(call, "min");
    const MOD_ARG *const max = Mod_Call_Get(call, "max");
    const CONFIG_OPTION_BOUNDS bounds = {
        .min = min != nullptr ? (double)min->number : (double)INT32_MIN,
        .max = max != nullptr ? (double)max->number : (double)INT32_MAX,
    };
    CONFIG_OPTION *const option = Config_Register(&(CONFIG_OPTION_DESC) {
        .name = key,
        .default_value = M_GetDefault(call),
        .bounds = min != nullptr || max != nullptr ? &bounds : nullptr,
    });
    if (option != nullptr && option->value.type == TVT_DYNAMIC_ENUM) {
        M_SeedValues(option, Mod_Call_Get(call, "values")->text);
    }
    const MOD_ARG *const tab = Mod_Call_Get(call, "tab");
    if (option == nullptr || tab == nullptr) {
        return;
    }
    const MOD_ARG *const before = Mod_Call_Get(call, "before");
    const MOD_ARG *const after = Mod_Call_Get(call, "after");
    Vector_Add(
        m_OptionRows,
        &(INJECT2_OPTION_ROW) {
            .key = Memory_DupStr(key),
            .tab = Memory_DupStr(tab->text),
            .before = before != nullptr ? Memory_DupStr(before->text) : nullptr,
            .after = after != nullptr ? Memory_DupStr(after->text) : nullptr,
        });
}

static char *M_CheckGate(const char *const name, const char *const value)
{
    const CONFIG_OPTION *const option = Config_FindOption(name);
    if (value == nullptr) {
        return option != nullptr && option->value.type == TVT_BOOL
            ? nullptr
            : String_Format("\"%s\" is not a boolean option", name);
    }
    if (option == nullptr || !M_IsEnumOption(option)) {
        return String_Format("\"%s\" is not an enum option", name);
    }
    TRX_VALUE parsed;
    if (!Value_Parse(
            option->value.type, Config_Option_GetEnumKey(option), value,
            &parsed)) {
        return String_Format("\"%s\" is not a value of option %s", value, name);
    }
    return nullptr;
}

static const M_MOD *M_FindMod(const char *const id)
{
    for (int32_t i = 0; i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        if (strcmp(mod->id, id) == 0) {
            return mod;
        }
    }
    return nullptr;
}

static const char *M_DescribeRequired(const char *const id)
{
    const M_MOD *const required = M_FindMod(id);
    if (required == nullptr) {
        return "is not installed";
    }
    if (required->parse_error != nullptr) {
        return "could not be read";
    }
    return nullptr;
}

// Returns the path of a file of a mod with the case that the file has on
// disk. Returns the path with the case of the name when the file does not
// exist.
static char *M_ResolveFile(const M_MOD *const mod, const char *const name)
{
    char *const joined = String_Format("%s/%s", mod->path, name);
    char *const resolved = GamePath_ResolveCase(joined);
    if (resolved == nullptr) {
        return joined;
    }
    Memory_Free(joined);
    return resolved;
}

// Returns the reason that a mod cannot load, or nullptr. A mod that names an
// option of another mod only finds it while that mod is installed.
static char *M_FindError(const M_MOD *const mod)
{
    if (mod->parse_error != nullptr) {
        return Memory_DupStr(mod->parse_error);
    }
    if (mod->failure != nullptr) {
        return Memory_DupStr(mod->failure);
    }
    const char *const failure = Inject2_Pack_GetFailure(mod->id);
    if (failure != nullptr) {
        return Memory_DupStr(failure);
    }
    for (int32_t i = 0; i < mod->manifest.count; i++) {
        const MOD_CALL *const call = &mod->manifest.calls[i];
        if (call->verb != MOD_VERB_SCRIPT && call->verb != MOD_VERB_SHADER) {
            continue;
        }
        const bool is_script = call->verb == MOD_VERB_SCRIPT;
        const char *const file = Mod_Call_Get(call, "file")->text;
        if (mod->is_zip) {
            return String_Format(
                "%s:%d:%d: a .zip mod cannot have %s", call->file, call->line,
                call->column, is_script ? "scripts" : "shaders");
        }
        if (!is_script
            && TRX_GL_Hooks_Find(Mod_Call_Get(call, "hook")->text) == nullptr) {
            return String_Format(
                "%s:%d:%d: no such shader hook: %s", call->file, call->line,
                call->column, Mod_Call_Get(call, "hook")->text);
        }
        if (!FS_IsSubPath(file)) {
            return String_Format(
                "%s:%d:%d: the file is not in the folder of the mod: %s",
                call->file, call->line, call->column, file);
        }
        char *const path = M_ResolveFile(mod, file);
        const bool exists = FS_Exists(path);
        Memory_Free(path);
        if (!exists) {
            return String_Format(
                "%s:%d:%d: no such file: %s", call->file, call->line,
                call->column, file);
        }
    }
    char *problem = nullptr;
    const MOD_CALL *const call =
        Mod_Manifest_FindBadGate(&mod->manifest, M_CheckGate, &problem);
    if (call == nullptr) {
        return nullptr;
    }
    char *error = String_Format(
        "%s:%d:%d: %s", call->file, call->line, call->column, problem);
    Memory_Free(problem);
    for (int32_t i = 0; i < mod->manifest.count; i++) {
        const MOD_CALL *const other = &mod->manifest.calls[i];
        if (other->verb != MOD_VERB_REQUIRES) {
            continue;
        }
        const char *const id = Mod_Call_Get(other, "id")->text;
        const char *const required = M_DescribeRequired(id);
        if (required != nullptr) {
            char *const hint = String_Format(
                "%s; the required mod %s %s", error, id, required);
            Memory_Free(error);
            error = hint;
        }
    }
    return error;
}

static const MOD_CALL *M_FindClosedGate(const MOD_MANIFEST *const manifest)
{
    for (int32_t i = 0; i < manifest->count; i++) {
        const MOD_CALL *const call = &manifest->calls[i];
        if (call->verb != MOD_VERB_WHEN && call->verb != MOD_VERB_UNLESS) {
            continue;
        }
        char *const gate = Mod_Call_GetGate(call);
        const bool holds = Inject2_Mods_IsGateOpen(gate);
        Memory_Free(gate);
        if (!holds) {
            return call;
        }
    }
    return nullptr;
}

static void M_Refresh(M_MOD *const mod)
{
    char *const error = M_FindError(mod);
    if (error != nullptr
        && (mod->error == nullptr || strcmp(mod->error, error) != 0)) {
        LOG_ERROR("mod %s cannot load: %s", mod->id, error);
    }
    Memory_Free(mod->error);
    mod->error = error;

    const MOD_CALL *const disabled = Mod_Manifest_FindDisabled(
        &mod->manifest, 0, Mod_Manifest_GetFirstLevel(&mod->manifest));
    const MOD_CALL *const closed = M_FindClosedGate(&mod->manifest);
    if (error != nullptr) {
        mod->state = INJECT2_MOD_FAILED;
        M_SetReason(&mod->reason, "%s", error);
    } else if (mod->manifest.is_other_game) {
        mod->state = INJECT2_MOD_OTHER_GAME;
        M_SetReason(&mod->reason, "the mod is not for tr%d", g_TRVersion);
    } else if (disabled != nullptr) {
        mod->state = INJECT2_MOD_DISABLED;
        M_SetReason(
            &mod->reason, "%s:%d:%d: %s", disabled->file, disabled->line,
            disabled->column, Mod_Call_Get(disabled, "reason")->text);
    } else if (closed != nullptr) {
        mod->state = INJECT2_MOD_OFF;
        const MOD_ARG *const value = Mod_Call_Get(closed, "value");
        const bool is_when = closed->verb == MOD_VERB_WHEN;
        M_SetReason(
            &mod->reason, "%s:%d:%d: option %s is %s%s", closed->file,
            closed->line, closed->column, Mod_Call_Get(closed, "option")->text,
            value != nullptr ? (is_when ? "not " : "")
                             : (is_when ? "off" : "on"),
            value != nullptr ? value->text : "");
    } else {
        mod->state = INJECT2_MOD_LOADED;
        M_SetReason(&mod->reason, nullptr);
    }
}

static void M_ValidateAll(void)
{
    for (int32_t i = 0; i < m_Mods->count; i++) {
        M_Refresh(Vector_Get(m_Mods, i));
    }
}

static int32_t M_FindIndex(const char *const id)
{
    for (int32_t i = 0; i < m_Mods->count; i++) {
        if (strcmp(((const M_MOD *)Vector_Get(m_Mods, i))->id, id) == 0) {
            return i;
        }
    }
    return -1;
}

// Returns whether the state of a mod that settings do not change lets it run:
// it did not fail, it is for this game and it is not disabled, and the same
// holds for the mods it requires.
static bool M_IsRunnable(const M_MOD *const mod, const int32_t depth)
{
    if (depth > m_Mods->count
        || (mod->state != INJECT2_MOD_LOADED
            && mod->state != INJECT2_MOD_OFF)) {
        return false;
    }
    for (int32_t i = 0; i < mod->manifest.count; i++) {
        const MOD_CALL *const call = &mod->manifest.calls[i];
        if (call->verb != MOD_VERB_REQUIRES) {
            continue;
        }
        const int32_t index = M_FindIndex(Mod_Call_Get(call, "id")->text);
        if (index < 0 || !M_IsRunnable(Vector_Get(m_Mods, index), depth + 1)) {
            return false;
        }
    }
    return true;
}

static void M_AddInLoadOrder(
    const int32_t index, bool *const visited, int32_t *const order,
    int32_t *const count)
{
    if (visited[index]) {
        return;
    }
    visited[index] = true;
    const M_MOD *const mod = Vector_Get(m_Mods, index);
    for (int32_t i = 0; i < mod->manifest.count; i++) {
        const MOD_CALL *const call = &mod->manifest.calls[i];
        if (call->verb == MOD_VERB_REQUIRES) {
            const int32_t required =
                M_FindIndex(Mod_Call_Get(call, "id")->text);
            if (required >= 0) {
                M_AddInLoadOrder(required, visited, order, count);
            }
        }
    }
    order[(*count)++] = index;
}

static void M_AddScripts(const M_MOD *const mod)
{
    if (!M_IsRunnable(mod, 0)) {
        return;
    }
    for (int32_t i = 0; i < mod->manifest.count; i++) {
        const MOD_CALL *const call = &mod->manifest.calls[i];
        if (call->verb != MOD_VERB_SCRIPT) {
            continue;
        }
        Vector_Add(
            m_Scripts,
            &(INJECT2_MOD_SCRIPT) {
                .id = Memory_DupStr(mod->id),
                .dir = Memory_DupStr(mod->path),
                .path = M_ResolveFile(mod, Mod_Call_Get(call, "file")->text),
            });
    }
}

static int32_t M_GetOrder(const MOD_CALL *const call)
{
    const MOD_ARG *const order = Mod_Call_Get(call, "order");
    return order != nullptr ? (int32_t)order->number : 0;
}

static bool M_IsShaderDropped(const M_MOD *const mod, const char *const path)
{
    for (int32_t i = 0;
         mod->failed_shaders != nullptr && i < mod->failed_shaders->count;
         i++) {
        if (strcmp(*(char **)Vector_Get(mod->failed_shaders, i), path) == 0) {
            return true;
        }
    }
    return false;
}

static void M_AddShaders(const M_MOD *const mod, const char *const hook)
{
    if (mod->state != INJECT2_MOD_LOADED || !M_IsRunnable(mod, 0)) {
        return;
    }
    for (int32_t i = 0; i < mod->manifest.count; i++) {
        const MOD_CALL *const call = &mod->manifest.calls[i];
        if (call->verb != MOD_VERB_SHADER
            || strcmp(Mod_Call_Get(call, "hook")->text, hook) != 0
            || !M_IsEnabled(mod, call)) {
            continue;
        }
        char *const path = M_ResolveFile(mod, Mod_Call_Get(call, "file")->text);
        if (M_IsShaderDropped(mod, path)) {
            Memory_Free(path);
            continue;
        }
        const INJECT2_MOD_SHADER shader = {
            .id = Memory_DupStr(mod->id),
            .dir = Memory_DupStr(mod->path),
            .path = path,
            .order = M_GetOrder(call),
        };
        int32_t at = m_Shaders->count;
        while (at > 0
               && ((INJECT2_MOD_SHADER *)Vector_Get(m_Shaders, at - 1))->order
                   > shader.order) {
            at--;
        }
        Vector_Insert(m_Shaders, at, &shader);
    }
}

static int M_CompareLoadOrder(const void *const a, const void *const b)
{
    const M_MOD *const mod_a = Vector_Get(m_Mods, *(const int32_t *)a);
    const M_MOD *const mod_b = Vector_Get(m_Mods, *(const int32_t *)b);
    if (mod_a->tier != mod_b->tier) {
        return mod_a->tier < mod_b->tier ? -1 : 1;
    }
    return strcmp(mod_a->id, mod_b->id);
}

// Returns the indices of all mods in load order: the mods that come with TRX
// first, then by folder and id, and each mod after the mods it requires.
static int32_t *M_GetLoadOrder(int32_t *const count)
{
    const int32_t mod_count = m_Mods->count;
    int32_t *const sorted = Memory_Alloc(sizeof(int32_t) * (mod_count + 1));
    int32_t *const order = Memory_Alloc(sizeof(int32_t) * (mod_count + 1));
    bool *const visited = Memory_Alloc(sizeof(bool) * (mod_count + 1));
    for (int32_t i = 0; i < mod_count; i++) {
        sorted[i] = i;
    }
    qsort(sorted, (size_t)mod_count, sizeof(int32_t), M_CompareLoadOrder);
    *count = 0;
    for (int32_t i = 0; i < mod_count; i++) {
        M_AddInLoadOrder(sorted[i], visited, order, count);
    }
    Memory_Free(visited);
    Memory_Free(sorted);
    return order;
}

static bool M_NamesName(const char *const gates, const char *const name)
{
    const size_t size = strlen(name);
    for (const char *at = gates; at != nullptr;) {
        const char *const start = *at == '!' ? at + 1 : at;
        if (strncmp(start, name, size) == 0
            && (start[size] == '\0' || start[size] == '\n'
                || start[size] == '=')) {
            return true;
        }
        at = strchr(at, '\n');
        at = at != nullptr ? at + 1 : nullptr;
    }
    return false;
}

// Returns whether the gates name an option by its full name or by the last
// part of it, as Config_FindOption finds options.
static bool M_NamesOption(const char *const gates, const char *const name)
{
    return M_NamesName(gates, name)
        || M_NamesName(gates, Config_ResolveOptionName(name));
}

bool Inject2_Mods_IsGateOpen(const char *const gates)
{
    return Mod_Gates_AllHold(gates, M_DoesGateHold);
}

void Inject2_Mods_Validate(void)
{
    M_Discover();
    M_ValidateAll();
}

bool Inject2_Mods_IsPathLoadable(const char *const path)
{
    const size_t prefix_length = strlen(INJECT2_PATH_PREFIX);
    const char *const id =
        strncmp(path, INJECT2_PATH_PREFIX, prefix_length) == 0
        ? path + prefix_length
        : path;
    const char *const at = strchr(id, '@');
    const size_t length = at != nullptr ? (size_t)(at - id) : strlen(id);
    for (int32_t i = 0; m_Mods != nullptr && i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        if (strlen(mod->id) == length && strncmp(mod->id, id, length) == 0) {
            return mod->error == nullptr;
        }
    }
    return true;
}

void Inject2_Mods_Apply(const GF_LEVEL *const level)
{
    M_Discover();
    M_ValidateAll();

    // A savegame in the legacy format stores items by their number, so an
    // item that is not in the level file would shift the items that follow it.
    const bool can_create_items = !SG_Manager_IsBoundSlotLegacy();
    for (int32_t i = 0; i < m_Mods->count; i++) {
        M_ApplyMod(
            Vector_Get(m_Mods, i), level, Level_Identity_GetHash(),
            can_create_items);
    }
}

uint64_t Inject2_Mods_GetChecksum(void)
{
    M_Discover();
    M_ValidateAll();
    uint64_t hash = Hash_FNV1a64_Init();
    for (int32_t i = 0; i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        hash = Hash_FNV1a64_UpdateString(hash, mod->id);
        hash = Hash_FNV1a64_UpdateU64(hash, mod->size);
        hash = Hash_FNV1a64_UpdateU64(hash, mod->mtime);
        hash = Hash_FNV1a64_UpdateU32(hash, (uint32_t)mod->state);
        if (mod->error != nullptr) {
            hash = Hash_FNV1a64_UpdateString(hash, mod->error);
        }
        for (int32_t j = 0; j < mod->manifest.count; j++) {
            const MOD_CALL *const call = &mod->manifest.calls[j];
            char *const gate = Mod_Call_GetGate(call);
            if (gate != nullptr) {
                hash =
                    Hash_FNV1a64_UpdateU32(hash, Inject2_Mods_IsGateOpen(gate));
                Memory_Free(gate);
            }
            for (int32_t k = 0; k < call->gate_count; k++) {
                hash = Hash_FNV1a64_UpdateU32(
                    hash, Inject2_Mods_IsGateOpen(call->gates[k]));
            }
        }
    }
    return hash;
}

void Inject2_Mods_DeclareOptions(void)
{
    M_Discover();
    if (m_OptionRows != nullptr) {
        for (int32_t i = 0; i < m_OptionRows->count; i++) {
            INJECT2_OPTION_ROW *const row = Vector_Get(m_OptionRows, i);
            Memory_FreePointer(&row->key);
            Memory_FreePointer(&row->tab);
            Memory_FreePointer(&row->before);
            Memory_FreePointer(&row->after);
        }
        Vector_Clear(m_OptionRows);
    } else {
        m_OptionRows = Vector_Create(sizeof(INJECT2_OPTION_ROW));
    }
    for (int32_t i = 0; i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        for (int32_t j = 0; j < mod->manifest.count; j++) {
            const MOD_CALL *const call = &mod->manifest.calls[j];
            if (call->verb == MOD_VERB_OPTION) {
                M_DeclareOption(mod, call);
            }
        }
    }
}

const INJECT2_OPTION_ROW *Inject2_Mods_GetOptionRows(int32_t *const count)
{
    *count = m_OptionRows != nullptr ? m_OptionRows->count : 0;
    return m_OptionRows != nullptr ? Vector_GetData(m_OptionRows) : nullptr;
}

const INJECT2_MOD_STATUS *Inject2_Mods_GetStatuses(int32_t *const count)
{
    if (m_Statuses == nullptr) {
        m_Statuses = Vector_Create(sizeof(INJECT2_MOD_STATUS));
    }
    for (int32_t i = 0; i < m_Statuses->count; i++) {
        INJECT2_MOD_STATUS *const status = Vector_Get(m_Statuses, i);
        Memory_FreePointer(&status->id);
        Memory_FreePointer(&status->reason);
    }
    Vector_Clear(m_Statuses);
    for (int32_t i = 0; m_Mods != nullptr && i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        const bool is_level = mod->state == INJECT2_MOD_LOADED;
        const char *reason = is_level ? mod->level_reason : mod->reason;
        if (is_level && mod->level_state == INJECT2_MOD_LOADED) {
            reason = mod->shader_failure;
        }
        Vector_Add(
            m_Statuses,
            &(INJECT2_MOD_STATUS) {
                .id = Memory_DupStr(mod->id),
                .state = is_level ? mod->level_state : mod->state,
                .reason = reason != nullptr ? Memory_DupStr(reason) : nullptr,
            });
    }
    *count = m_Statuses->count;
    return Vector_GetData(m_Statuses);
}

const INJECT2_MOD_SCRIPT *Inject2_Mods_GetScripts(int32_t *const count)
{
    Inject2_Pack_Init();
    M_Discover();
    M_ValidateAll();
    if (m_Scripts == nullptr) {
        m_Scripts = Vector_Create(sizeof(INJECT2_MOD_SCRIPT));
    }
    for (int32_t i = 0; i < m_Scripts->count; i++) {
        INJECT2_MOD_SCRIPT *const script = Vector_Get(m_Scripts, i);
        Memory_FreePointer(&script->id);
        Memory_FreePointer(&script->dir);
        Memory_FreePointer(&script->path);
    }
    Vector_Clear(m_Scripts);

    int32_t mod_count = 0;
    int32_t *const order = M_GetLoadOrder(&mod_count);
    for (int32_t i = 0; i < mod_count; i++) {
        M_AddScripts(Vector_Get(m_Mods, order[i]));
    }
    Memory_Free(order);
    *count = m_Scripts->count;
    return Vector_GetData(m_Scripts);
}

const INJECT2_MOD_SHADER *Inject2_Mods_GetShaders(
    const char *const hook, int32_t *const count)
{
    Inject2_Pack_Init();
    M_Discover();
    M_ValidateAll();
    if (m_Shaders == nullptr) {
        m_Shaders = Vector_Create(sizeof(INJECT2_MOD_SHADER));
    }
    for (int32_t i = 0; i < m_Shaders->count; i++) {
        INJECT2_MOD_SHADER *const shader = Vector_Get(m_Shaders, i);
        Memory_FreePointer(&shader->id);
        Memory_FreePointer(&shader->dir);
        Memory_FreePointer(&shader->path);
    }
    Vector_Clear(m_Shaders);

    int32_t mod_count = 0;
    int32_t *const order = M_GetLoadOrder(&mod_count);
    for (int32_t i = 0; i < mod_count; i++) {
        M_AddShaders(Vector_Get(m_Mods, order[i]), hook);
    }
    Memory_Free(order);
    *count = m_Shaders->count;
    return Vector_GetData(m_Shaders);
}

bool Inject2_Mods_IsShaderGate(const char *const option_name)
{
    for (int32_t i = 0; m_Mods != nullptr && i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        bool has_shaders = false;
        for (int32_t j = 0; j < mod->manifest.count; j++) {
            const MOD_CALL *const call = &mod->manifest.calls[j];
            if (call->verb != MOD_VERB_SHADER) {
                continue;
            }
            has_shaders = true;
            char *const gates = Mod_Call_GetGates(call, nullptr);
            const bool names =
                gates != nullptr && M_NamesOption(gates, option_name);
            Memory_Free(gates);
            if (names) {
                return true;
            }
        }
        if (has_shaders && mod->gates != nullptr
            && M_NamesOption(mod->gates, option_name)) {
            return true;
        }
    }
    return false;
}

bool Inject2_Mods_IsRunnable(const char *const id)
{
    const int32_t index = m_Mods != nullptr ? M_FindIndex(id) : -1;
    return index >= 0 && M_IsRunnable(Vector_Get(m_Mods, index), 0);
}

void Inject2_Mods_SetFailure(const char *const id, const char *const reason)
{
    const int32_t index = m_Mods != nullptr ? M_FindIndex(id) : -1;
    if (index < 0) {
        return;
    }
    M_MOD *const mod = Vector_Get(m_Mods, index);
    Memory_Free(mod->failure);
    mod->failure = Memory_DupStr(reason);
    M_Refresh(mod);
}

void Inject2_Mods_SetShaderFailure(
    const char *const id, const char *const path, const char *const reason)
{
    const int32_t index = m_Mods != nullptr ? M_FindIndex(id) : -1;
    if (index < 0) {
        return;
    }
    M_MOD *const mod = Vector_Get(m_Mods, index);
    LOG_ERROR("mod %s drops a shader: %s", mod->id, reason);
    if (mod->failed_shaders == nullptr) {
        mod->failed_shaders = Vector_Create(sizeof(char *));
    }
    char *const copy = Memory_DupStr(path);
    Vector_Add(mod->failed_shaders, &copy);
    char *const joined = mod->shader_failure == nullptr
        ? Memory_DupStr(reason)
        : String_Format("%s; %s", mod->shader_failure, reason);
    Memory_Free(mod->shader_failure);
    mod->shader_failure = joined;
}
