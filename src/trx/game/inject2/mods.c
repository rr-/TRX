#include <trx/game/inject2/mods.h>

#include <trx/config/registry.h>
#include <trx/core/filesystem.h>
#include <trx/core/hash.h>
#include <trx/core/log.h>
#include <trx/core/memory.h>
#include <trx/core/strings.h>
#include <trx/core/vector.h>
#include <trx/game/inject2/manifest.h>
#include <trx/game/inject2/zip.h>
#include <trx/game/items.h>
#include <trx/game/level/identity.h>
#include <trx/game/objects/names.h>
#include <trx/game/paths.h>
#include <trx/game/rooms.h>
#include <trx/game/savegame.h>
#include <trx/version.h>

#include <string.h>

#define M_MANIFEST_NAME "mod.txt"

typedef struct {
    char *id;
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

static void M_AddMod(const char *const root, const char *const name)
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
    M_MOD mod = { .id = Memory_DupStr(id) };
    char *const source = is_zip ? Memory_DupStr(path)
                                : String_Format("%s/%s", path, M_MANIFEST_NAME);
    FS_GetMeta(source, &mod.size, &mod.mtime);
    Memory_Free(source);
    M_SOURCE source_info = { .path = path, .is_zip = is_zip };
    if (SHOULD(Mod_Manifest_ParseWithIncludes(
            text, label, M_ReadInclude, &source_info, &mod.manifest))) {
        Vector_Add(m_Mods, &mod);
    } else {
        Memory_FreePointer(&mod.id);
    }
    Memory_Free(label);
    Memory_Free(text);

done:
    Memory_Free(path);
    Memory_Free(id);
}

static void M_Discover(void)
{
    VECTOR *const dirs =
        GamePath_GetSearchDirs(GAME_DYNAMIC_PATH_INJECTION_FILE);
    uint64_t dirs_hash = Hash_FNV1a64_Init();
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
                    M_AddMod(root, name);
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

static bool M_IsEnabled(const M_MOD *const mod, const MOD_CALL *const call)
{
    const MOD_ARG *const when = Mod_Call_Get(call, "when");
    if (when == nullptr) {
        return true;
    }
    const CONFIG_OPTION *const option = Config_FindOption(when->text);
    if (option == nullptr || option->value.type != TVT_BOOL) {
        LOG_WARNING(
            "mod %s, line %d: \"%s\" is not a boolean option", mod->id,
            call->line, when->text);
        return false;
    }
    return option->value.as_bool;
}

static bool M_IsModEnabled(const M_MOD *const mod)
{
    for (int32_t i = 0; i < mod->manifest.count; i++) {
        const MOD_CALL *const call = &mod->manifest.calls[i];
        if (call->verb == MOD_VERB_WHEN
            && !Inject2_Mods_IsOptionOn(Mod_Call_Get(call, "option")->text)) {
            return false;
        }
        if (call->verb == MOD_VERB_UNLESS
            && Inject2_Mods_IsOptionOn(Mod_Call_Get(call, "option")->text)) {
            return false;
        }
    }
    return true;
}

static int64_t M_GetInt(
    const MOD_CALL *const call, const char *const name, const int64_t fallback)
{
    const MOD_ARG *const arg = Mod_Call_Get(call, name);
    return arg != nullptr ? arg->number : fallback;
}

static void M_CreateItem(const M_MOD *const mod, const MOD_CALL *const call)
{
    const char *const type = Mod_Call_Get(call, "type")->text;
    const char *const name = Mod_Call_Get(call, "name")->text;
    const OBJECT_ID object_id = Object_IdFromKey(type);
    if (object_id == NO_OBJECT) {
        LOG_WARNING(
            "mod %s, line %d: \"%s\" names no object", mod->id, call->line,
            type);
        return;
    }
    if (Item_GetByName(name) != nullptr) {
        LOG_WARNING(
            "mod %s, line %d: an item is already named \"%s\"", mod->id,
            call->line, name);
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
            "mod %s, line %d: the level has no room %d", mod->id, call->line,
            item->room_num);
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
            "mod %s, line %d: no item is named \"%s\"", mod->id, call->line,
            name);
        return;
    }

    const int16_t room_num = (int16_t)M_GetInt(call, "room", NO_ROOM);
    const int32_t x = (int32_t)M_GetInt(call, "x", 0);
    const int32_t z = (int32_t)M_GetInt(call, "z", 0);
    const ROOM *const room = Room_Get(room_num);
    if (room == nullptr || x < 0 || z < 0 || x >= room->size.x
        || z >= room->size.z) {
        LOG_WARNING(
            "mod %s, line %d: the level has no sector %d,%d in room %d",
            mod->id, call->line, x, z, room_num);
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

static void M_ApplyMod(
    const M_MOD *const mod, const GF_LEVEL *const level, const uint64_t hash,
    const bool can_create_items)
{
    if (!M_IsModEnabled(mod)) {
        return;
    }
    bool applies = true;
    for (int32_t i = 0; i < mod->manifest.count; i++) {
        const MOD_CALL *const call = &mod->manifest.calls[i];
        switch (call->verb) {
        case MOD_VERB_LEVEL: {
            const char *const file = Mod_Call_Get(call, "file")->text;
            const uint64_t expected =
                (uint64_t)Mod_Call_Get(call, "hash")->number;
            // Consecutive headers are alternatives.
            if (i == 0 || mod->manifest.calls[i - 1].verb != MOD_VERB_LEVEL) {
                applies = false;
            }
            const bool found = level->path != nullptr
                && String_Equivalent(file, M_BaseName(level->path));
            if (found && expected != hash) {
                LOG_INFO(
                    "mod %s: skipping the section for %s, whose structure "
                    "hash is %016llx and not %016llx",
                    mod->id, file, (unsigned long long)hash,
                    (unsigned long long)expected);
            }
            applies |= found && expected == hash;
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
                    "mod %s, line %d: not creating an item for a legacy "
                    "savegame",
                    mod->id, call->line);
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

static void M_DeclareOption(const M_MOD *const mod, const MOD_CALL *const call)
{
    const char *const key = Mod_Call_Get(call, "key")->text;
    const char *const type = Mod_Call_Get(call, "type")->text;
    const char *const default_text = Mod_Call_Get(call, "default")->text;
    if (strcmp(type, "bool") != 0) {
        LOG_WARNING(
            "mod %s, line %d: \"%s\" is not a type of option", mod->id,
            call->line, type);
        return;
    }
    const bool is_true = strcmp(default_text, "true") == 0;
    if (!is_true && strcmp(default_text, "false") != 0) {
        LOG_WARNING(
            "mod %s, line %d: \"%s\" is not true or false", mod->id, call->line,
            default_text);
        return;
    }
    if (Config_FindOption(key) != nullptr) {
        return;
    }

    const CONFIG_OPTION *const option = Config_Register(&(CONFIG_OPTION_DESC) {
        .name = key,
        .default_value = { .type = TVT_BOOL, .as_bool = is_true },
    });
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

bool Inject2_Mods_IsOptionOn(const char *const name)
{
    const CONFIG_OPTION *const option = Config_FindOption(name);
    return option != nullptr && option->value.type == TVT_BOOL
        && option->value.as_bool;
}

bool Inject2_Mods_IsGateOpen(const char *const gate)
{
    if (gate[0] == '!') {
        return !Inject2_Mods_IsOptionOn(gate + 1);
    }
    return Inject2_Mods_IsOptionOn(gate);
}

void Inject2_Mods_Apply(const GF_LEVEL *const level)
{
    M_Discover();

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
    uint64_t hash = Hash_FNV1a64_Init();
    for (int32_t i = 0; i < m_Mods->count; i++) {
        const M_MOD *const mod = Vector_Get(m_Mods, i);
        hash = Hash_FNV1a64_UpdateString(hash, mod->id);
        hash = Hash_FNV1a64_UpdateU64(hash, mod->size);
        hash = Hash_FNV1a64_UpdateU64(hash, mod->mtime);
        for (int32_t j = 0; j < mod->manifest.count; j++) {
            const MOD_CALL *const call = &mod->manifest.calls[j];
            const MOD_ARG *const when =
                call->verb == MOD_VERB_WHEN || call->verb == MOD_VERB_UNLESS
                ? Mod_Call_Get(call, "option")
                : Mod_Call_Get(call, "when");
            if (when == nullptr) {
                continue;
            }
            const CONFIG_OPTION *const option = Config_FindOption(when->text);
            hash = Hash_FNV1a64_UpdateU32(
                hash,
                option != nullptr && option->value.type == TVT_BOOL
                    && option->value.as_bool);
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
