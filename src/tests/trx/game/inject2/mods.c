#include <harness/harness.h>

#include <trx/config/registry.h>
#include <trx/core/filesystem.h>
#include <trx/core/memory.h>
#include <trx/core/vector.h>
#include <trx/game/game_flow/types.h>
#include <trx/game/inject2/mods.h>
#include <trx/game/inject2/pack.h>
#include <trx/game/items.h>
#include <trx/game/objects/names.h>
#include <trx/game/paths.h>
#include <trx/game/rooms.h>
#include <trx/game/savegame.h>
#include <trx/version.h>

#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
    const char *id;
    const char *text;
    // The text of the init.lua of the mod, or nullptr for none.
    const char *script;
} M_MOD_FILE;

static const M_MOD_FILE m_Files[] = {
    { "loaded", "id(\"loaded\")\nwhen(opt.on)\n" },
    { "broken", "id(\"broken\")\nbogus(1)\n" },
    { "off", "id(\"off\")\nwhen(opt.off)\n" },
    { "unless_on", "id(\"unless_on\")\nunless(opt.on)\n" },
    { "disabled", "id(\"disabled\")\ndisabled(\"off for now\")\n" },
    { "unknown", "id(\"unknown\")\nwhen(nope.x)\nrequires(\"absent\")\n" },
    { "packfail", "id(\"packfail\")\n" },
    { "r_base", "id(\"r_base\")\n" },
    { "r_dep", "id(\"r_dep\")\nrequires(\"r_base\")\n" },
    { "enum_on", "id(\"enum_on\")\nwhen(opt.mode=flat)\n" },
    { "enum_off", "id(\"enum_off\")\nwhen(opt.mode=ring)\n" },
    { "enum_unless", "id(\"enum_unless\")\nunless(opt.mode=flat)\n" },
    { "enum_bad", "id(\"enum_bad\")\nwhen(opt.mode=cube)\n" },
    { "enum_bool", "id(\"enum_bool\")\nwhen(opt.on=flat)\n" },
    { "bool_enum", "id(\"bool_enum\")\nunless(opt.mode)\n" },
    { "s_b", "requires(\"s_c\")\nscript(\"init.lua\")\n", "" },
    { "s_c", "when(opt.off)\nscript(\"init.lua\")\n", "" },
    { "s_a", "script(\"init.lua\")\n", "" },
    { "s_dis", "disabled(\"no\")\nscript(\"init.lua\")\n", "" },
    { "s_other", "game(tr2)\nscript(\"init.lua\")\n", "" },
    { "s_req", "requires(\"broken\")\nscript(\"init.lua\")\n", "" },
    { "s_missing", "script(\"nope.lua\")\n" },
    { "s_up", "script(\"../s_a/init.lua\")\n" },
    { "g_late", "shader(post_color, \"init.lua\", order=5)\n", "" },
    { "g_early", "shader(post_color, \"init.lua\", order=-1)\n", "" },
    { "g_tie", "shader(post_color, \"init.lua\", order=5)\n", "" },
    { "g_off", "when(opt.off)\nshader(post_color, \"init.lua\")\n", "" },
    {
        "g_calls",
        "shader(post_color, \"init.lua\", when=opt.off)\n"
        "shader(post_color, \"init.lua\", when=opt.mode=flat)\n",
        "",
    },
    { "g_up", "shader(post_color, \"/g_late/init.lua\")\n", "" },
    { "g_hook", "shader(pre_color, \"init.lua\")\n", "" },
    { "elsewhere", "id(\"elsewhere\")\nwhen(nope.x)\ngame(tr2)\n" },
    {
        "changes",
        "level(\"a.phd\", hash=0x1)\npalette_entry(index=1)\n"
        "level(\"b.phd\", hash=0x2)\npalette_entry(index=1)\n",
    },
    {
        "section_off",
        "level(\"c.phd\", hash=0x5)\ndisabled(\"no\")\n"
        "palette_entry(index=1)\n",
    },
    {
        "typed",
        "option(mod.level, type=int, default=2, min=1, max=3)\n"
        "option(mod.water, type=enum, default=ps1, values=[pc, ps1])\n",
    },
    {
        "section_twice",
        "level(\"e.phd\")\ndisabled(\"old\")\npalette_entry(index=1)\n"
        "level(\"e.phd\", hash=0x5)\npalette_entry(index=1)\n",
    },
};

static char m_Root[64];
static bool m_IsReady = false;
static const char *m_PackFailure = nullptr;
static CONFIG_OPTION m_OptionOn = {
    .value = { .type = TVT_BOOL, .as_bool = true },
};
static CONFIG_OPTION m_OptionOff = {
    .value = { .type = TVT_BOOL, .as_bool = false },
};
static CONFIG_OPTION m_OptionMode = {
    .value = { .type = TVT_DYNAMIC_ENUM, .as_str = "flat" },
};
static uint64_t m_Hash = 0;
static CONFIG_OPTION m_Registered[4];
static CONFIG_OPTION_BOUNDS m_RegisteredBounds[4];
static int32_t m_RegisteredCount = 0;
static char m_Seeded[128];

int32_t g_TRVersion = 1;

static void M_Cleanup(void)
{
    char path[160];
    for (size_t i = 0; i < sizeof(m_Files) / sizeof(m_Files[0]); i++) {
        snprintf(path, sizeof(path), "%s/%s/mod.txt", m_Root, m_Files[i].id);
        unlink(path);
        snprintf(path, sizeof(path), "%s/%s/init.lua", m_Root, m_Files[i].id);
        unlink(path);
        snprintf(path, sizeof(path), "%s/%s", m_Root, m_Files[i].id);
        rmdir(path);
    }
    rmdir(m_Root);
}

static void M_Setup(void)
{
    if (m_IsReady) {
        return;
    }
    m_IsReady = true;
    snprintf(m_Root, sizeof(m_Root), "/tmp/trx-mods-XXXXXX");
    CHECK_NOT_NULL(mkdtemp(m_Root));
    char path[160];
    for (size_t i = 0; i < sizeof(m_Files) / sizeof(m_Files[0]); i++) {
        snprintf(path, sizeof(path), "%s/%s", m_Root, m_Files[i].id);
        mkdir(path, 0700);
        snprintf(path, sizeof(path), "%s/%s/mod.txt", m_Root, m_Files[i].id);
        FILE *fp = fopen(path, "wb");
        fputs(m_Files[i].text, fp);
        fclose(fp);
        if (m_Files[i].script != nullptr) {
            snprintf(
                path, sizeof(path), "%s/%s/init.lua", m_Root, m_Files[i].id);
            fp = fopen(path, "wb");
            fputs(m_Files[i].script, fp);
            fclose(fp);
        }
    }
    atexit(M_Cleanup);
}

static const INJECT2_MOD_STATUS *M_Find(const char *const id)
{
    M_Setup();
    Inject2_Mods_Validate();
    int32_t count = 0;
    const INJECT2_MOD_STATUS *const statuses = Inject2_Mods_GetStatuses(&count);
    for (int32_t i = 0; i < count; i++) {
        if (strcmp(statuses[i].id, id) == 0) {
            return &statuses[i];
        }
    }
    TEST_FAIL("no status for %s", id);
    return nullptr;
}

static void M_CheckState(
    const char *const id, const INJECT2_MOD_STATE state,
    const char *const reason)
{
    const INJECT2_MOD_STATUS *const status = M_Find(id);
    if (status == nullptr) {
        return;
    }
    CHECK_EQ_INT(status->state, state);
    if (reason == nullptr) {
        CHECK_NULL(status->reason);
    } else if (
        status->reason == nullptr
        || strstr(status->reason, reason) == nullptr) {
        TEST_FAIL(
            "reason \"%s\" lacks \"%s\"",
            status->reason != nullptr ? status->reason : "(none)", reason);
    }
}

static void M_Apply(const char *const path, const uint64_t hash)
{
    M_Setup();
    GF_LEVEL level = { .path = (char *)path };
    m_Hash = hash;
    Inject2_Mods_Apply(&level);
}

static CONFIG_OPTION *M_Register(const CONFIG_OPTION_DESC *const desc)
{
    CONFIG_OPTION *const option = &m_Registered[m_RegisteredCount];
    *option = (CONFIG_OPTION) {
        .name = desc->name,
        .value = desc->default_value,
        .default_value = desc->default_value,
    };
    if (desc->bounds != nullptr) {
        m_RegisteredBounds[m_RegisteredCount] = *desc->bounds;
        option->bounds = &m_RegisteredBounds[m_RegisteredCount];
    }
    m_RegisteredCount++;
    return option;
}

static const CONFIG_OPTION *M_FindRegistered(const char *const name)
{
    for (int32_t i = 0; i < m_RegisteredCount; i++) {
        if (strcmp(m_Registered[i].name, name) == 0) {
            return &m_Registered[i];
        }
    }
    TEST_FAIL("%s is not registered", name);
    return nullptr;
}

CONFIG_OPTION *Config_FindOption(const char *const path)
{
    return strcmp(path, "opt.on") == 0  ? &m_OptionOn
        : strcmp(path, "opt.off") == 0  ? &m_OptionOff
        : strcmp(path, "opt.mode") == 0 ? &m_OptionMode
                                        : nullptr;
}

bool Value_Parse(
    const TRX_VALUE_TYPE type, const void *const param, const char *const str,
    TRX_VALUE *const out)
{
    out->type = type;
    out->as_str = str;
    return strcmp(str, "ring") == 0 || strcmp(str, "flat") == 0;
}

bool Value_Equal(const TRX_VALUE *const a, const TRX_VALUE *const b)
{
    return a->type == b->type && strcmp(a->as_str, b->as_str) == 0;
}

CONFIG_OPTION *Config_Register(const CONFIG_OPTION_DESC *const desc)
{
    if (m_RegisteredCount < 4) {
        return M_Register(desc);
    }
    return nullptr;
}

const void *Config_Option_GetEnumKey(const CONFIG_OPTION *const option)
{
    return option;
}

const TRX_VALUE *Config_Option_GetBaseValue(const CONFIG_OPTION *const option)
{
    return &option->value;
}

void DynamicEnum_ResetValues(const void *const token)
{
    snprintf(m_Seeded, sizeof(m_Seeded), ",");
}

bool DynamicEnum_AddValue(
    const void *const token, const char *const value, const char *const label)
{
    const size_t length = strlen(m_Seeded);
    snprintf(m_Seeded + length, sizeof(m_Seeded) - length, "%s,", value);
    return true;
}

void DynamicEnum_SetValueEnabled(
    const void *const token, const char *const value, const bool enabled)
{
}

bool DynamicEnum_IsValidValue(const void *const token, const char *const value)
{
    char needle[64];
    snprintf(needle, sizeof(needle), ",%s,", value);
    return strstr(m_Seeded, needle) != nullptr;
}

const char *Config_ResolveOptionName(const char *const option_name)
{
    const char *const dot = strrchr(option_name, '.');
    return dot != nullptr ? dot + 1 : option_name;
}

char *GamePath_ResolveCase(const char *const path)
{
    return FS_Exists(path) ? Memory_DupStr(path) : nullptr;
}

VECTOR *GamePath_GetSearchDirs(const GAME_DYNAMIC_PATH path)
{
    M_Setup();
    VECTOR *const dirs = Vector_Create(sizeof(char *));
    char *const root = Memory_DupStr(m_Root);
    Vector_Add(dirs, &root);
    return dirs;
}

void Inject2_Pack_Init(void)
{
}

const char *Inject2_Pack_GetFailure(const char *const mod_id)
{
    return strcmp(mod_id, "packfail") == 0 ? m_PackFailure : nullptr;
}

uint64_t Level_Identity_GetHash(void)
{
    return m_Hash;
}

bool SG_Manager_IsBoundSlotLegacy(void)
{
    return false;
}

OBJECT_ID Object_IdFromKey(const char *const key)
{
    return NO_OBJECT;
}

int16_t Item_Create(void)
{
    return -1;
}

ITEM *Item_Get(const int16_t num)
{
    return nullptr;
}

ITEM *Item_GetByName(const char *const name)
{
    return nullptr;
}

int16_t Item_GetIndex(const ITEM *const item)
{
    return -1;
}

int32_t Item_GetLevelCount(void)
{
    return 0;
}

bool Item_SetName(const int16_t item_num, const char *const name)
{
    return false;
}

ROOM *Room_Get(const int32_t room_num)
{
    return nullptr;
}

SECTOR *Room_GetUnitSector(
    const ROOM *const room, const int32_t x_sector, const int32_t z_sector)
{
    return nullptr;
}

void Room_AddSectorTrigger(SECTOR *const sector, const int16_t *const data)
{
}

TEST(reports_a_loaded_mod)
{
    M_CheckState("loaded", INJECT2_MOD_LOADED, nullptr);
}

TEST(reports_a_mod_that_cannot_be_read)
{
    M_CheckState(
        "broken", INJECT2_MOD_FAILED, "broken/mod.txt:2:1: unknown verb");
}

TEST(reports_a_mod_that_a_when_turns_off)
{
    M_CheckState(
        "off", INJECT2_MOD_OFF, "off/mod.txt:2:1: option opt.off is off");
    M_CheckState(
        "unless_on", INJECT2_MOD_OFF,
        "unless_on/mod.txt:2:1: option opt.on is on");
}

TEST(reports_a_mod_that_an_enum_gate_turns_off)
{
    M_CheckState("enum_on", INJECT2_MOD_LOADED, nullptr);
    M_CheckState(
        "enum_off", INJECT2_MOD_OFF,
        "mod.txt:2:1: option opt.mode is not ring");
    M_CheckState(
        "enum_unless", INJECT2_MOD_OFF, "mod.txt:2:1: option opt.mode is flat");
    m_OptionMode.value.as_str = "ring";
    M_CheckState("enum_off", INJECT2_MOD_LOADED, nullptr);
    M_CheckState("enum_unless", INJECT2_MOD_LOADED, nullptr);
    M_CheckState("enum_on", INJECT2_MOD_OFF, "opt.mode is not flat");
    m_OptionMode.value.as_str = "flat";
}

TEST(reports_a_mod_with_a_bad_enum_gate)
{
    M_CheckState(
        "enum_bad", INJECT2_MOD_FAILED,
        "\"cube\" is not a value of option opt.mode");
    M_CheckState(
        "enum_bool", INJECT2_MOD_FAILED, "\"opt.on\" is not an enum option");
    M_CheckState(
        "bool_enum", INJECT2_MOD_FAILED,
        "\"opt.mode\" is not a boolean option");
}

TEST(changes_the_checksum_with_the_value_of_an_enum_gate)
{
    M_Setup();
    const uint64_t flat = Inject2_Mods_GetChecksum();
    m_OptionMode.value.as_str = "ring";
    const uint64_t ring = Inject2_Mods_GetChecksum();
    m_OptionMode.value.as_str = "flat";
    CHECK(flat != ring);
    CHECK(flat == Inject2_Mods_GetChecksum());
}

TEST(lists_the_scripts_of_runnable_mods_in_load_order)
{
    M_Setup();
    int32_t count = 0;
    const INJECT2_MOD_SCRIPT *scripts = Inject2_Mods_GetScripts(&count);
    CHECK_EQ_INT(count, 3);
    if (count == 3) {
        CHECK_EQ_STR(scripts[0].id, "s_a");
        CHECK_EQ_STR(scripts[1].id, "s_c");
        CHECK_EQ_STR(scripts[2].id, "s_b");
        char path[160];
        snprintf(path, sizeof(path), "%s/s_a/init.lua", m_Root);
        CHECK_EQ_STR(scripts[0].path, path);
        snprintf(path, sizeof(path), "%s/s_a", m_Root);
        CHECK_EQ_STR(scripts[0].dir, path);
    }
    M_CheckState(
        "s_missing", INJECT2_MOD_FAILED, "mod.txt:1:1: no such file: nope.lua");
    M_CheckState(
        "s_up", INJECT2_MOD_FAILED,
        "mod.txt:1:1: the file is not in the folder of the mod: "
        "../s_a/init.lua");

    Inject2_Mods_SetFailure("s_c", "init.lua:1: boom");
    M_CheckState("s_c", INJECT2_MOD_FAILED, "init.lua:1: boom");
    scripts = Inject2_Mods_GetScripts(&count);
    CHECK_EQ_INT(count, 1);
    if (count == 1) {
        CHECK_EQ_STR(scripts[0].id, "s_a");
    }
}

TEST(runs_no_mod_that_requires_a_mod_whose_script_failed)
{
    M_Setup();
    CHECK(Inject2_Mods_IsRunnable("r_base"));
    CHECK(Inject2_Mods_IsRunnable("r_dep"));
    CHECK(!Inject2_Mods_IsRunnable("absent"));

    Inject2_Mods_SetFailure("r_base", "init.lua:1: boom");
    CHECK(!Inject2_Mods_IsRunnable("r_base"));
    CHECK(!Inject2_Mods_IsRunnable("r_dep"));
}

TEST(lists_the_shaders_of_loaded_mods_by_order_then_load_order)
{
    M_Setup();
    int32_t count = 0;
    const INJECT2_MOD_SHADER *shaders =
        Inject2_Mods_GetShaders("post_color", &count);
    CHECK_EQ_INT(count, 4);
    if (count == 4) {
        CHECK_EQ_STR(shaders[0].id, "g_early");
        CHECK_EQ_INT(shaders[0].order, -1);
        CHECK_EQ_STR(shaders[1].id, "g_calls");
        CHECK_EQ_INT(shaders[1].order, 0);
        CHECK_EQ_STR(shaders[2].id, "g_late");
        CHECK_EQ_STR(shaders[3].id, "g_tie");
        char path[160];
        snprintf(path, sizeof(path), "%s/g_late/init.lua", m_Root);
        CHECK_EQ_STR(shaders[2].path, path);
        snprintf(path, sizeof(path), "%s/g_late", m_Root);
        CHECK_EQ_STR(shaders[2].dir, path);
    }
    M_CheckState("g_off", INJECT2_MOD_OFF, "option opt.off is off");
    M_CheckState(
        "g_hook", INJECT2_MOD_FAILED,
        "mod.txt:1:1: no such shader hook: "
        "pre_color");

    m_OptionMode.value.as_str = "ring";
    shaders = Inject2_Mods_GetShaders("post_color", &count);
    m_OptionMode.value.as_str = "flat";
    CHECK_EQ_INT(count, 3);
    if (count == 3) {
        CHECK_EQ_STR(shaders[1].id, "g_late");
    }

    Inject2_Mods_SetFailure("g_late", "late.glsl:1: no");
    shaders = Inject2_Mods_GetShaders("post_color", &count);
    CHECK_EQ_INT(count, 3);
    if (count == 3) {
        CHECK_EQ_STR(shaders[2].id, "g_tie");
    }
    M_CheckState(
        "g_up", INJECT2_MOD_FAILED,
        "mod.txt:1:1: the file is not in the folder of the mod: "
        "/g_late/init.lua");

    char path[160];
    snprintf(path, sizeof(path), "%s/g_tie/init.lua", m_Root);
    Inject2_Mods_SetShaderFailure("g_tie", path, "init.lua:1: bad");
    M_CheckState("g_tie", INJECT2_MOD_LOADED, "init.lua:1: bad");
    shaders = Inject2_Mods_GetShaders("post_color", &count);
    CHECK_EQ_INT(count, 2);
    for (int32_t i = 0; i < count; i++) {
        CHECK(strcmp(shaders[i].id, "g_tie") != 0);
    }
}

TEST(finds_the_settings_that_gate_shaders)
{
    M_Setup();
    M_CheckState("loaded", INJECT2_MOD_LOADED, nullptr);
    CHECK(Inject2_Mods_IsShaderGate("opt.mode"));
    CHECK(Inject2_Mods_IsShaderGate("opt.off"));
    CHECK(!Inject2_Mods_IsShaderGate("opt.on"));
    CHECK(!Inject2_Mods_IsShaderGate("opt"));
}

TEST(reports_a_mod_for_other_games)
{
    M_CheckState("elsewhere", INJECT2_MOD_OTHER_GAME, "not for tr1");
}

TEST(reports_a_mod_that_disabled_turns_off)
{
    M_CheckState("disabled", INJECT2_MOD_DISABLED, "off for now");
}

TEST(reports_a_mod_with_an_unknown_option_and_blocks_its_payloads)
{
    M_CheckState(
        "unknown", INJECT2_MOD_FAILED, "\"nope.x\" is not a boolean option");
    M_CheckState(
        "unknown", INJECT2_MOD_FAILED, "required mod absent is not installed");
    Inject2_Mods_Validate();
    CHECK(!Inject2_Mods_IsPathLoadable("inject2:unknown"));
    CHECK(!Inject2_Mods_IsPathLoadable("inject2:unknown@a.phd"));
    CHECK(Inject2_Mods_IsPathLoadable("inject2:loaded"));
    CHECK(Inject2_Mods_IsPathLoadable("inject2:other"));
}

TEST(reports_a_mod_that_the_pack_could_not_compile)
{
    M_Setup();
    m_PackFailure = "packfail/mod.txt:2:1: missing field x";
    M_CheckState("packfail", INJECT2_MOD_FAILED, "missing field x");
    Inject2_Mods_Validate();
    CHECK(!Inject2_Mods_IsPathLoadable("inject2:packfail"));
    m_PackFailure = nullptr;
    M_CheckState("packfail", INJECT2_MOD_LOADED, nullptr);
}

TEST(reports_a_section_that_the_level_no_longer_matches)
{
    M_Apply("data/a.phd", 0x9);
    M_CheckState("changes", INJECT2_MOD_SKIPPED, "a.phd changed");
    M_Apply("data/a.phd", 0x1);
    M_CheckState("changes", INJECT2_MOD_LOADED, nullptr);
    M_Apply("data/zzz.phd", 0x9);
    M_CheckState("changes", INJECT2_MOD_LOADED, nullptr);
}

TEST(reports_a_disabled_section_for_the_level)
{
    M_Apply("data/c.phd", 0x77);
    M_CheckState("section_off", INJECT2_MOD_DISABLED, "c.phd: no");
    M_Apply("data/d.phd", 0x77);
    M_CheckState("section_off", INJECT2_MOD_LOADED, nullptr);
}

TEST(reports_a_section_that_a_disabled_section_for_the_file_does_not_hide)
{
    M_Apply("data/e.phd", 0x5);
    M_CheckState("section_twice", INJECT2_MOD_LOADED, nullptr);
    M_Apply("data/e.phd", 0x9);
    M_CheckState("section_twice", INJECT2_MOD_DISABLED, "e.phd: old");
}

TEST(declares_int_and_enum_options)
{
    M_Setup();
    m_RegisteredCount = 0;
    Inject2_Mods_DeclareOptions();
    const CONFIG_OPTION *const level = M_FindRegistered("mod.level");
    if (level != nullptr) {
        CHECK_EQ_INT(level->value.type, TVT_S32);
        CHECK_EQ_INT(level->value.as_int, 2);
        CHECK_NOT_NULL(level->bounds);
        if (level->bounds != nullptr) {
            CHECK_EQ_INT((int32_t)level->bounds->min, 1);
            CHECK_EQ_INT((int32_t)level->bounds->max, 3);
        }
    }
    const CONFIG_OPTION *const water = M_FindRegistered("mod.water");
    if (water != nullptr) {
        CHECK_EQ_INT(water->value.type, TVT_DYNAMIC_ENUM);
        CHECK_EQ_STR(water->value.as_str, "ps1");
        CHECK_EQ_STR(m_Seeded, ",pc,ps1,");
    }
}
