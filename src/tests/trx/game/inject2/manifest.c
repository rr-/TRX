#include <harness/harness.h>

#include <trx/core/memory.h>
#include <trx/core/strings.h>
#include <trx/game/inject2/manifest.h>

#include <string.h>

typedef struct {
    const char *name;
    const char *text;
} M_FILE;

static const char *const m_GameMod =
    "id(\"a\")\n"
    "title(\"t\")\n"
    "game(tr1)\n"
    "include(\"tr1/edits.txt\")\n"
    "game(tr2)\n"
    "level(\"b.tr2\", hash=2)\n"
    "item_pos_edit(item=2)\n"
    "game(tr1)\n"
    "item_pos_edit(item=3)\n";

static const char *M_Error(const char *const text)
{
    static char message[256];
    MOD_MANIFEST manifest;
    RESULT result = Mod_Manifest_Parse(text, "mod.txt", &manifest);
    if (IS_OK(result)) {
        return nullptr;
    }
    snprintf(message, sizeof(message), "%s", result.msg);
    IGNORE(result);
    return message;
}

TEST(parses_the_calls_of_a_mod)
{
    MOD_MANIFEST manifest;
    const RESULT result = Mod_Manifest_Parse(
        "id(\"mod\")\n"
        "# a comment\n"
        "\n"
        "level(\"level8a.phd\", hash=0xFF)  # trailing comment\n"
        "create_item(tr1:mummy, name=m, room=25, x=-5, y=2, z=3, flags=0x100,"
        " when=gameplay.option)\n"
        "trigger(20, 3, 8, item=m)\n",
        "mod.txt", &manifest);
    CHECK(IS_OK(result));
    CHECK_EQ_INT(manifest.count, 4);
    if (manifest.count != 4) {
        return;
    }

    CHECK_EQ_INT(manifest.calls[0].verb, MOD_VERB_ID);
    CHECK_EQ_STR(Mod_Call_Get(&manifest.calls[0], "id")->text, "mod");

    const MOD_CALL *const level = &manifest.calls[1];
    CHECK_EQ_INT(level->line, 4);
    CHECK_EQ_STR(Mod_Call_Get(level, "file")->text, "level8a.phd");
    CHECK_EQ_INT(Mod_Call_Get(level, "hash")->number, 0xFF);

    const MOD_CALL *const item = &manifest.calls[2];
    CHECK_EQ_STR(Mod_Call_Get(item, "object")->text, "tr1:mummy");
    CHECK_EQ_INT(Mod_Call_Get(item, "x")->number, -5);
    CHECK_EQ_INT(Mod_Call_Get(item, "flags")->number, 0x100);
    CHECK_EQ_STR(Mod_Call_Get(item, "when")->text, "gameplay.option");
    CHECK_NULL(Mod_Call_Get(item, "angle"));

    const MOD_CALL *const trigger = &manifest.calls[3];
    CHECK_EQ_INT(Mod_Call_Get(trigger, "room")->number, 20);
    CHECK_EQ_INT(Mod_Call_Get(trigger, "z")->number, 8);
    CHECK_EQ_STR(Mod_Call_Get(trigger, "item")->text, "m");
    Mod_Manifest_Free(&manifest);
}

TEST(reads_the_model_and_sample_calls)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "insert(\"a.wad2\", slot=83)\n"
        "append(\"a.wad2\", slot=328, as=save_crystal_option)\n"
        "append(\"a.wad2\", slot=329, as=400)\n"
        "static(\"a.wad2\", slot=3, as=12)\n"
        "sprite_sequence(\"a.wad2\", slot=0, as=alphabet, kind=static2d)\n"
        "sample(\"s.wav\", id=save_crystal, volume=1, chance=2, pitch=3,"
        " range=4, characteristics=5)\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 6);
    if (manifest.count != 6) {
        return;
    }
    CHECK_EQ_INT(Mod_Call_Get(&manifest.calls[0], "slot")->number, 83);
    CHECK_EQ_STR(
        Mod_Call_Get(&manifest.calls[1], "as")->text, "save_crystal_option");
    CHECK(Mod_Call_Get(&manifest.calls[2], "as")->text == nullptr);
    CHECK_EQ_INT(Mod_Call_Get(&manifest.calls[2], "as")->number, 400);
    CHECK_EQ_INT(Mod_Call_Get(&manifest.calls[3], "as")->number, 12);
    CHECK_EQ_STR(Mod_Call_Get(&manifest.calls[4], "as")->text, "alphabet");
    CHECK_EQ_STR(Mod_Call_Get(&manifest.calls[4], "kind")->text, "static2d");
    CHECK_EQ_STR(Mod_Call_Get(&manifest.calls[5], "id")->text, "save_crystal");
    CHECK_EQ_INT(Mod_Call_Get(&manifest.calls[5], "range")->number, 4);
    Mod_Manifest_Free(&manifest);
}

TEST(reads_a_sixty_four_bit_hash)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "level(\"a.phd\", hash=0x7a589c3e0e9b67fc)\n", "mod.txt", &manifest)));
    CHECK(
        (uint64_t)Mod_Call_Get(&manifest.calls[0], "hash")->number
        == 0x7a589c3e0e9b67fcull);
    Mod_Manifest_Free(&manifest);
}

TEST(reports_an_unknown_verb_with_its_position)
{
    CHECK_EQ_STR(
        M_Error("id(\"a\")\n  explode(1)\n"),
        "mod.txt:2:3: unknown verb explode");
}

TEST(reports_an_unknown_argument_with_its_position)
{
    CHECK_EQ_STR(
        M_Error("trigger(room=1, x=1, z=1, item=a, speed=3)\n"),
        "mod.txt:1:35: unknown argument speed");
}

TEST(reports_a_value_of_the_wrong_type)
{
    CHECK_EQ_STR(
        M_Error("trigger(room=a, x=1, z=1, item=m)\n"),
        "mod.txt:1:14: expected an integer for room");
    CHECK_EQ_STR(
        M_Error("level(7, hash=1)\n"),
        "mod.txt:1:7: expected a string for file");
    CHECK_EQ_STR(
        M_Error("trigger(1, 2, 3, item=\"m\")\n"),
        "mod.txt:1:23: expected a name for item, written without quotes: m");
    CHECK_EQ_STR(
        M_Error("shader(\"post_color\", \"a.glsl\")\n"),
        "mod.txt:1:8: expected a name for hook, written without quotes: "
        "post_color");
}

TEST(reports_a_missing_argument)
{
    CHECK_EQ_STR(
        M_Error("trigger(room=1, x=1, z=1)\n"),
        "mod.txt:1:1: missing argument item");
}

TEST(reports_malformed_lines)
{
    CHECK_NOT_NULL(M_Error("id(\"a\"\n"));
    CHECK_NOT_NULL(M_Error("id(\"a)\n"));
    CHECK_NOT_NULL(M_Error("id(\"a\") junk\n"));
    CHECK_NOT_NULL(M_Error("trigger(room=1, 2, 3, item=a)\n"));
    CHECK_NOT_NULL(M_Error("trigger(room=1, room=2, x=1, z=1, item=a)\n"));
    CHECK_NOT_NULL(M_Error("id(\"a\", \"b\")\n"));
}

TEST(accepts_a_manifest_without_a_final_newline)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse("title(\"x\")", "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 1);
    Mod_Manifest_Free(&manifest);
}

TEST(reads_the_record_calls_with_lists_and_nested_calls)
{
    MOD_MANIFEST manifest;
    const RESULT result = Mod_Manifest_Parse(
        "floor_edit(room=59, x=1, z=-2, fixes=[trig_param("
        "action_type=6, old_param=38), music_one_shot()])\n"
        "reface(room=0, source_index=0x11)\n"
        "mesh_edit(object=static3d(14), centre=[0, -1, 2], face_edits=[])\n"
        "anim_texture(index=5, textures=[1576, 2168])\n",
        "mod.txt", &manifest);
    CHECK(IS_OK(result));
    CHECK_EQ_INT(manifest.count, 4);
    if (manifest.count != 4) {
        return;
    }

    const MOD_CALL *const floor = &manifest.calls[0];
    CHECK_EQ_INT(floor->verb, MOD_VERB_RECORD);
    CHECK_EQ_STR(floor->block, "floor_edits");
    CHECK_NULL(floor->kind);
    CHECK_EQ_INT(floor->record.count, 4);
    CHECK_EQ_STR(floor->record.keys[2], "z");
    CHECK_EQ_INT(floor->record.items[2].number, -2);
    const MOD_VALUE *const fixes = &floor->record.items[3];
    CHECK_EQ_INT(fixes->type, MOD_VALUE_LIST);
    CHECK_EQ_INT(fixes->count, 2);
    CHECK_EQ_STR(fixes->items[0].text, "trig_param");
    CHECK_EQ_INT(fixes->items[0].count, 2);
    CHECK_EQ_INT(fixes->items[1].type, MOD_VALUE_CALL);
    CHECK_EQ_INT(fixes->items[1].count, 0);

    const MOD_CALL *const reface = &manifest.calls[1];
    CHECK_EQ_STR(reface->block, "room_edits");
    CHECK_EQ_STR(reface->kind, "reface");
    CHECK_EQ_INT(reface->record.items[1].number, 0x11);

    const MOD_VALUE *const mesh = &manifest.calls[2].record;
    CHECK_EQ_STR(mesh->items[0].text, "static3d");
    CHECK_NULL(mesh->items[0].keys[0]);
    CHECK_EQ_INT(mesh->items[1].count, 3);
    CHECK_EQ_INT(mesh->items[1].items[1].number, -1);

    CHECK_EQ_STR(manifest.calls[3].block, "anim_textures");
    Mod_Manifest_Free(&manifest);
}

TEST(reads_an_added_animated_texture)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "anim_texture_add(textures=[212, 213, 214])\n", "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 1);
    if (manifest.count == 1) {
        CHECK_EQ_STR(manifest.calls[0].block, "anim_texture_adds");
    }
    Mod_Manifest_Free(&manifest);
}

static RESULT M_ReadFile(
    void *const user, const char *const name, char **const text)
{
    const M_FILE *const file = user;
    if (strcmp(name, file->name) != 0) {
        return ERR;
    }
    *text = Memory_DupStr(file->text);
    return OK;
}

TEST(continues_a_record_over_line_breaks)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "frame_replace(object=7, anims=[\n"
        "    anim(anim=0, frames=[\n"
        "        1, 2,\n"
        "        3, 4\n"
        "    ])\n"
        "])\n"
        "title(\"x\")\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 2);
    CHECK_EQ_INT(manifest.calls[1].line, 7);
    const MOD_VALUE *const anim = &manifest.calls[0].record.items[1].items[0];
    CHECK_EQ_INT(anim->items[1].count, 4);
    Mod_Manifest_Free(&manifest);
    CHECK_NOT_NULL(M_Error("floor_edit(room=1,\n x=2\n"));
}

TEST(reads_the_name_of_a_file_of_records)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "cinematic_frame(\"frames.bin\")\n", "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 1);
    CHECK_EQ_STR(manifest.calls[0].block, "cinematic_frames");
    CHECK_EQ_STR(manifest.calls[0].record.items[0].text, "frames.bin");
    Mod_Manifest_Free(&manifest);
}

TEST(reads_the_calls_of_animation_commands_and_frames)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "anim_command_edit(object=7, anim=1, commands=["
        "sound_fx(frame=2, effect=162, environment=water), deactivate()])\n"
        "anim_frame(object=7, anim=1, bounds=[-1, 1, -2, 2, -3, 3],"
        " offset=[0, 4, 0], mesh_rots=[5, 6])\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 2);
    CHECK_EQ_STR(manifest.calls[0].block, "anim_cmd_edits");
    const MOD_VALUE *const commands = &manifest.calls[0].record.items[2];
    CHECK_EQ_INT(commands->count, 2);
    CHECK_EQ_STR(commands->items[0].text, "sound_fx");
    CHECK_EQ_STR(commands->items[0].items[2].text, "water");
    CHECK_EQ_STR(commands->items[1].text, "deactivate");
    CHECK_EQ_STR(manifest.calls[1].block, "frame_replace");
    CHECK_EQ_STR(manifest.calls[1].kind, "frame");
    CHECK_EQ_INT(manifest.calls[1].record.items[2].count, 6);
    Mod_Manifest_Free(&manifest);
}

TEST(reads_the_name_of_a_file_of_words)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "demo_data(\"demo_data.bin\")\n", "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 1);
    CHECK_EQ_STR(manifest.calls[0].block, "demo_data");
    Mod_Manifest_Free(&manifest);
}

TEST(reads_an_included_file_in_place)
{
    M_FILE file = {
        .name = "edits.txt",
        .text = "# edits\nitem_pos_edit(item=1)\nitem_pos_edit(item=2)\n",
    };
    MOD_MANIFEST manifest;
    const RESULT result = Mod_Manifest_ParseWithIncludes(
        "id(\"a\")\ninclude(\"edits.txt\")\ntitle(\"t\")\n", "mod.txt",
        M_ReadFile, &file, 0, &manifest);
    CHECK(IS_OK(result));
    CHECK_EQ_INT(manifest.count, 4);
    if (manifest.count == 4) {
        CHECK_EQ_INT(manifest.calls[1].verb, MOD_VERB_RECORD);
        CHECK_EQ_INT(manifest.calls[2].record.items[0].number, 2);
        CHECK_EQ_INT(manifest.calls[3].verb, MOD_VERB_TITLE);
    }
    Mod_Manifest_Free(&manifest);
}

TEST(reports_an_include_that_cannot_be_read)
{
    CHECK_EQ_STR(
        M_Error("include(\"none.txt\")\n"),
        "mod.txt:1:1: cannot read none.txt");
    M_FILE file = { .name = "bad.txt", .text = "item_pos_edit(item=)\n" };
    MOD_MANIFEST manifest;
    const RESULT result = Mod_Manifest_ParseWithIncludes(
        "include(\"bad.txt\")\n", "mod.txt", M_ReadFile, &file, 0, &manifest);
    CHECK(!IS_OK(result));
    CHECK_EQ_STR(result.msg, "bad.txt:1:20: expected a value");
    IGNORE(result);
}

TEST(keeps_the_calls_of_the_game)
{
    M_FILE file = {
        .name = "tr1/edits.txt",
        .text = "level(\"a.phd\", hash=1)\nitem_pos_edit(item=1)\n",
    };
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_ParseWithIncludes(
        m_GameMod, "a/mod.txt", M_ReadFile, &file, 1, &manifest)));
    CHECK(!manifest.is_other_game);
    CHECK_EQ_INT(manifest.count, 5);
    if (manifest.count == 5) {
        CHECK_EQ_INT(manifest.calls[0].verb, MOD_VERB_ID);
        CHECK_EQ_INT(manifest.calls[1].verb, MOD_VERB_TITLE);
        CHECK_EQ_INT(manifest.calls[2].record.items[0].number, 3);
        CHECK_EQ_INT(manifest.calls[3].verb, MOD_VERB_LEVEL);
        CHECK_EQ_STR(manifest.calls[3].file, "a/tr1/edits.txt");
        CHECK_EQ_INT(manifest.calls[4].record.items[0].number, 1);
    }
    Mod_Manifest_Free(&manifest);
}

TEST(does_not_read_the_files_of_other_games)
{
    M_FILE file = { .name = "none.txt", .text = "" };
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_ParseWithIncludes(
        m_GameMod, "a/mod.txt", M_ReadFile, &file, 2, &manifest)));
    CHECK_EQ_INT(manifest.count, 4);
    if (manifest.count == 4) {
        CHECK_EQ_INT(manifest.calls[2].verb, MOD_VERB_LEVEL);
        CHECK_EQ_INT(manifest.calls[3].record.items[0].number, 2);
    }
    Mod_Manifest_Free(&manifest);
}

TEST(keeps_no_calls_of_a_mod_for_other_games)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_ParseWithIncludes(
        m_GameMod, "a/mod.txt", nullptr, nullptr, 3, &manifest)));
    CHECK(manifest.is_other_game);
    CHECK_EQ_INT(manifest.count, 0);
    Mod_Manifest_Free(&manifest);

    CHECK(IS_OK(Mod_Manifest_ParseWithIncludes(
        "id(\"a\")\nitem_pos_edit(item=1)\n", "a/mod.txt", nullptr, nullptr, 3,
        &manifest)));
    CHECK(!manifest.is_other_game);
    CHECK_EQ_INT(manifest.count, 2);
    Mod_Manifest_Free(&manifest);
}

TEST(does_not_check_the_lines_of_other_games)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_ParseWithIncludes(
        "game(tr2)\nbogus(\ngame(tr1)\nid(\"a\")\n", "a/mod.txt", nullptr,
        nullptr, 1, &manifest)));
    CHECK_EQ_INT(manifest.count, 1);
    Mod_Manifest_Free(&manifest);
}

TEST(keeps_every_game_without_a_game_to_read_for)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "game(tr1)\nitem_pos_edit(item=1)\ngame(tr4)\n", "mod.txt",
        &manifest)));
    CHECK_EQ_INT(manifest.count, 3);
    CHECK_EQ_INT(manifest.calls[0].verb, MOD_VERB_GAME);
    Mod_Manifest_Free(&manifest);
}

TEST(rejects_a_game_in_an_included_file)
{
    M_FILE file = {
        .name = "edits.txt",
        .text = "item_pos_edit(item=1)\ngame(tr2)\n",
    };
    MOD_MANIFEST manifest;
    const RESULT result = Mod_Manifest_ParseWithIncludes(
        "game(tr1)\ninclude(\"edits.txt\")\n", "a/mod.txt", M_ReadFile, &file,
        1, &manifest);
    CHECK(!IS_OK(result));
    CHECK_EQ_STR(result.msg, "a/edits.txt:2:1: game(...) only goes in mod.txt");
    IGNORE(result);
}

TEST(rejects_an_unknown_game)
{
    CHECK_EQ_STR(M_Error("game(tr5)\n"), "mod.txt:1:6: unknown game tr5");
}

TEST(reads_level_headers_and_requirements)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "level(\"a.phd\", hash=1)\n"
        "level(\"a.phd\", hash=2)\n"
        "requires(\"other\")\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 3);
    CHECK_EQ_STR(Mod_Call_Get(&manifest.calls[2], "id")->text, "other");
    Mod_Manifest_Free(&manifest);
}

TEST(reads_the_setting_that_turns_a_mod_off)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "unless(visuals.fix_texture_issues)\n", "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 1);
    CHECK_EQ_INT(manifest.calls[0].verb, MOD_VERB_UNLESS);
    CHECK_EQ_STR(
        Mod_Call_Get(&manifest.calls[0], "option")->text,
        "visuals.fix_texture_issues");
    Mod_Manifest_Free(&manifest);
}

TEST(rejects_unless_without_a_setting)
{
    MOD_MANIFEST manifest;
    const RESULT result =
        Mod_Manifest_Parse("unless()\n", "mod.txt", &manifest);
    CHECK(!IS_OK(result));
    IGNORE(result);
}

TEST(reads_options_and_the_setting_that_gates_a_mod)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "option(gameplay.fix_floor_data_issues, type=bool, default=true, "
        "tab=gameplay_fixes, before=visuals.fix_texture_issues)\n"
        "when(gameplay.fix_floor_data_issues)\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 2);
    const MOD_CALL *const option = &manifest.calls[0];
    CHECK_EQ_INT(option->verb, MOD_VERB_OPTION);
    CHECK_EQ_STR(
        Mod_Call_Get(option, "key")->text, "gameplay.fix_floor_data_issues");
    CHECK_EQ_STR(Mod_Call_Get(option, "type")->text, "bool");
    CHECK_EQ_STR(Mod_Call_Get(option, "default")->text, "true");
    CHECK_EQ_STR(Mod_Call_Get(option, "tab")->text, "gameplay_fixes");
    CHECK_NULL(Mod_Call_Get(option, "after"));
    CHECK_EQ_INT(manifest.calls[1].verb, MOD_VERB_WHEN);
    CHECK_EQ_STR(
        Mod_Call_Get(&manifest.calls[1], "option")->text,
        "gameplay.fix_floor_data_issues");
    Mod_Manifest_Free(&manifest);
}

static bool M_IsOn(const char *const name, const char *const value)
{
    if (value != nullptr) {
        return strcmp(name, "e") == 0 && strcmp(value, "x") == 0;
    }
    return strcmp(name, "a") == 0 || strcmp(name, "b") == 0;
}

static char *M_Check(const char *const name, const char *const value)
{
    return M_IsOn(name, value)
            || (value != nullptr && strcmp(name, "e") == 0
                && strcmp(value, "y") == 0)
        ? nullptr
        : String_Format("%s=%s", name, value != nullptr ? value : "");
}

static char *M_Gates(const char *const text)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(text, "mod.txt", &manifest)));
    char *const gates = Mod_Manifest_GetGates(&manifest);
    Mod_Manifest_Free(&manifest);
    return gates;
}

TEST(collects_every_when_and_unless_as_a_gate)
{
    char *const gates = M_Gates("when(a)\nunless(c)\nwhen(b)\n");
    CHECK_EQ_STR(gates, "a\n!c\nb");
    Memory_Free(gates);
    CHECK_NULL(M_Gates("id(\"m\")\n"));
}

TEST(collects_the_value_of_an_enum_gate)
{
    char *const gates = M_Gates("when(e=x)\nunless(e=y)\nwhen(a)\n");
    CHECK_EQ_STR(gates, "e=x\n!e=y\na");
    Memory_Free(gates);
}

TEST(requires_all_gates_to_hold)
{
    CHECK(Mod_Gates_AllHold(nullptr, M_IsOn));
    CHECK(Mod_Gates_AllHold("a", M_IsOn));
    CHECK(Mod_Gates_AllHold("a\nb\n!c", M_IsOn));
    CHECK(!Mod_Gates_AllHold("a\nc", M_IsOn));
    CHECK(!Mod_Gates_AllHold("c\na", M_IsOn));
    CHECK(!Mod_Gates_AllHold("a\n!b", M_IsOn));
    CHECK(!Mod_Gates_AllHold("!a", M_IsOn));
    CHECK(Mod_Gates_AllHold("e=x\na", M_IsOn));
    CHECK(Mod_Gates_AllHold("!e=y", M_IsOn));
    CHECK(!Mod_Gates_AllHold("e=y", M_IsOn));
    CHECK(!Mod_Gates_AllHold("!e=x", M_IsOn));
    CHECK(!Mod_Gates_AllHold("e", M_IsOn));
}

TEST(finds_a_call_that_names_a_missing_option)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "when(a)\n"
        "create_item(tr1:x, name=m, room=1, x=1, y=2, z=3, when=b)\n"
        "unless(c)\n",
        "mod.txt", &manifest)));
    char *problem = nullptr;
    const MOD_CALL *const call =
        Mod_Manifest_FindBadGate(&manifest, M_Check, &problem);
    CHECK_NOT_NULL(call);
    if (call != nullptr) {
        CHECK_EQ_INT(call->line, 3);
        CHECK_EQ_STR(problem, "c=");
    }
    Memory_Free(problem);
    Mod_Manifest_Free(&manifest);
}

TEST(finds_no_missing_option_when_all_exist)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "when(a)\nunless(b)\nwhen(e=y)\n"
        "floor_edit(room=1, when=e=x)\n",
        "mod.txt", &manifest)));
    char *problem = nullptr;
    CHECK_NULL(Mod_Manifest_FindBadGate(&manifest, M_Check, &problem));
    CHECK_NULL(problem);
    Mod_Manifest_Free(&manifest);
}

TEST(reads_a_script_before_the_first_level)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_ParseWithIncludes(
        "level(\"a.phd\", hash=0x1)\n"
        "game(tr1)\n"
        "script(\"init.lua\")\n",
        "mod.txt", nullptr, nullptr, 1, &manifest)));
    CHECK_EQ_INT(manifest.calls[0].verb, MOD_VERB_SCRIPT);
    CHECK_EQ_STR(Mod_Call_Get(&manifest.calls[0], "file")->text, "init.lua");
    Mod_Manifest_Free(&manifest);
    CHECK_EQ_STR(
        M_Error("level(\"a.phd\", hash=0x1)\nscript(\"init.lua\")\n"),
        "mod.txt:2:1: script belongs before the first level");
}

TEST(rejects_a_level_hash_of_zero)
{
    const char *const error = M_Error("level(\"a.phd\", hash=0x0)\n");
    CHECK_NOT_NULL(error);
    if (error != nullptr) {
        CHECK(
            strstr(error, "mod.txt:1:1: hash 0 is not a level hash")
            != nullptr);
    }
}

TEST(rejects_a_level_without_a_hash_unless_disabled)
{
    const char *const error = M_Error("id(\"m\")\nlevel(\"a.phd\")\n");
    CHECK_NOT_NULL(error);
    if (error != nullptr) {
        CHECK(strstr(error, "mod.txt:2:1: level needs a hash") != nullptr);
    }
    CHECK_NULL(M_Error(
        "level(\"a.phd\")\ndisabled(\"no hash yet\")\n"
        "level(\"b.phd\", hash=0x5)\n"));
}

TEST(finds_the_disabled_statement_of_a_section)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "id(\"m\")\nlevel(\"a.phd\", hash=0x1)\ndisabled(\"why\")\n"
        "level(\"b.phd\", hash=0x2)\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(Mod_Manifest_GetFirstLevel(&manifest), 1);
    CHECK_EQ_INT(Mod_Manifest_GetSectionEnd(&manifest, 1), 3);
    CHECK_NULL(Mod_Manifest_FindDisabled(&manifest, 0, 1));
    const MOD_CALL *const call = Mod_Manifest_FindDisabled(&manifest, 1, 3);
    CHECK_NOT_NULL(call);
    if (call != nullptr) {
        CHECK_EQ_STR(Mod_Call_Get(call, "reason")->text, "why");
    }
    CHECK_NULL(Mod_Manifest_FindDisabled(&manifest, 3, 4));
    Mod_Manifest_Free(&manifest);
}

static MOD_SECTION_MATCH M_Match(
    const MOD_MANIFEST *const manifest, const char *const file_name,
    const uint64_t hash, const int32_t cause_line)
{
    const MOD_CALL *cause = nullptr;
    const MOD_SECTION_MATCH match =
        Mod_Manifest_MatchLevel(manifest, file_name, hash, &cause);
    if (cause_line == 0) {
        CHECK_NULL(cause);
    } else if (cause == nullptr) {
        TEST_FAIL("no cause for %s", file_name);
    } else {
        CHECK_EQ_INT(cause->line, cause_line);
    }
    return match;
}

TEST(matches_the_sections_of_a_level)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "level(\"a.phd\", hash=0x1)\nlevel(\"a.phd\", hash=0x2)\n"
        "palette_entry(index=1)\n"
        "level(\"b.phd\", hash=0x3)\npalette_entry(index=1)\n"
        "level(\"c.phd\")\ndisabled(\"off\")\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(M_Match(&manifest, "A.PHD", 0x2, 0), MOD_SECTION_APPLIES);
    CHECK_EQ_INT(M_Match(&manifest, "b.phd", 0x9, 4), MOD_SECTION_SKIPPED);
    CHECK_EQ_INT(M_Match(&manifest, "a.phd", 0x9, 1), MOD_SECTION_SKIPPED);
    CHECK_EQ_INT(M_Match(&manifest, "c.phd", 0x9, 7), MOD_SECTION_DISABLED);
    CHECK_EQ_INT(M_Match(&manifest, "d.phd", 0x9, 0), MOD_SECTION_NONE);
    CHECK_EQ_INT(M_Match(&manifest, nullptr, 0x9, 0), MOD_SECTION_NONE);
    CHECK_EQ_INT(Mod_Manifest_GetSectionEnd(&manifest, 0), 3);
    CHECK_EQ_INT(Mod_Manifest_GetSectionEnd(&manifest, 3), 5);
    CHECK_EQ_INT(Mod_Manifest_GetSectionEnd(&manifest, 5), 7);
    Mod_Manifest_Free(&manifest);
}

TEST(applies_a_section_when_another_section_of_the_file_does_not)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "level(\"a.phd\", hash=0x1)\npalette_entry(index=1)\n"
        "level(\"a.phd\", hash=0x2)\npalette_entry(index=1)\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(M_Match(&manifest, "a.phd", 0x2, 0), MOD_SECTION_APPLIES);
    CHECK_EQ_INT(M_Match(&manifest, "a.phd", 0x1, 0), MOD_SECTION_APPLIES);
    CHECK_EQ_INT(M_Match(&manifest, "a.phd", 0x9, 1), MOD_SECTION_SKIPPED);
    Mod_Manifest_Free(&manifest);
}

TEST(applies_a_section_when_a_disabled_section_names_the_same_file)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "level(\"a.phd\")\ndisabled(\"old\")\npalette_entry(index=1)\n"
        "level(\"a.phd\", hash=0x2)\npalette_entry(index=1)\n"
        "level(\"b.phd\", hash=0x2)\npalette_entry(index=1)\n"
        "level(\"b.phd\")\ndisabled(\"old\")\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(M_Match(&manifest, "a.phd", 0x2, 0), MOD_SECTION_APPLIES);
    CHECK_EQ_INT(M_Match(&manifest, "b.phd", 0x2, 0), MOD_SECTION_APPLIES);
    CHECK_EQ_INT(M_Match(&manifest, "a.phd", 0x9, 2), MOD_SECTION_DISABLED);
    Mod_Manifest_Free(&manifest);
}

TEST(reports_a_disabled_section_whose_hash_differs)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "level(\"a.phd\", hash=0x1)\ndisabled(\"old\")\n"
        "palette_entry(index=1)\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(M_Match(&manifest, "a.phd", 0x9, 2), MOD_SECTION_DISABLED);
    CHECK_EQ_INT(M_Match(&manifest, "a.phd", 0x1, 2), MOD_SECTION_DISABLED);
    Mod_Manifest_Free(&manifest);
}

static void M_CheckOptionError(const char *const text, const char *const error)
{
    MOD_MANIFEST manifest;
    const RESULT result = Mod_Manifest_Parse(text, "mod.txt", &manifest);
    CHECK(!IS_OK(result));
    if (!IS_OK(result) && strstr(result.msg, error) == nullptr) {
        TEST_FAIL("\"%s\" lacks \"%s\"", result.msg, error);
    }
    IGNORE(result);
    Mod_Manifest_Free(&manifest);
}

TEST(parses_typed_options)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "option(a.b, type=bool, default=true)\n"
        "option(a.c, type=int, default=-2, min=-5, max=5)\n"
        "option(a.d, type=enum, default=pc, values=[pc, ps1])\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 3);
    if (manifest.count == 3) {
        CHECK_EQ_INT(Mod_Call_Get(&manifest.calls[1], "default")->number, -2);
        CHECK_EQ_STR(
            Mod_Call_Get(&manifest.calls[2], "values")->text, "pc\nps1");
    }
    Mod_Manifest_Free(&manifest);
}

TEST(rejects_bad_typed_options)
{
    M_CheckOptionError(
        "option(a.b, type=float, default=1)\n",
        "mod.txt:1:18: expected bool, int or enum for type");
    M_CheckOptionError(
        "option(a.b, type=bool, default=1)\n",
        "expected true or false for default");
    M_CheckOptionError(
        "option(a.b, type=int, default=x)\n",
        "expected an integer for default");
    M_CheckOptionError(
        "option(a.b, type=int, default=9, max=5)\n",
        "the default is out of the range of min and max");
    M_CheckOptionError(
        "option(a.b, type=int, default=-9, min=-5)\n",
        "the default is out of the range of min and max");
    M_CheckOptionError(
        "option(a.b, type=int, default=3, min=5, max=1)\n",
        "mod.txt:1:45: max is less than min");
    M_CheckOptionError(
        "option(a.b, type=int, default=3, max=2147483648)\n",
        "mod.txt:1:38: expected a 32-bit integer for max");
    M_CheckOptionError(
        "option(a.b, type=int, default=0, min=-2147483649)\n",
        "expected a 32-bit integer for min");
    M_CheckOptionError(
        "option(a.b, type=int, default=2147483648)\n",
        "expected a 32-bit integer for default");
    M_CheckOptionError(
        "option(a.b, type=bool, default=true, min=1)\n",
        "only an int option takes min");
    M_CheckOptionError(
        "option(a.b, type=int, default=1, values=[a])\n",
        "only an enum option takes values");
    M_CheckOptionError(
        "option(a.b, type=enum, default=a)\n", "missing argument values");
    M_CheckOptionError(
        "option(a.b, type=enum, default=c, values=[a, b])\n",
        "the default is not one of values");
    M_CheckOptionError(
        "option(a.b, type=enum, default=a, values=[a, ])\n",
        "expected a name in the list");
}

static char *M_CallGates(const char *const text, const char *const base)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(text, "mod.txt", &manifest)));
    char *const gates = manifest.count == 1
        ? Mod_Call_GetGates(&manifest.calls[0], base)
        : nullptr;
    Mod_Manifest_Free(&manifest);
    return gates;
}

static void M_CheckCallGates(
    const char *const text, const char *const base, const char *const expected)
{
    char *const gates = M_CallGates(text, base);
    if (expected == nullptr) {
        CHECK_NULL(gates);
    } else {
        CHECK_EQ_STR(gates, expected);
    }
    Memory_Free(gates);
}

TEST(reads_the_gates_of_a_record)
{
    M_CheckCallGates(
        "floor_edit(room=1, x=2, z=3, when=a, unless=[b, c])\n", nullptr,
        "a\n!b\n!c");
    M_CheckCallGates("floor_edit(room=1, unless=b)\n", "m", "m\n!b");
    M_CheckCallGates("floor_edit(room=1)\n", nullptr, nullptr);
    M_CheckCallGates("floor_edit(room=1)\n", "m", "m");
    M_CheckCallGates(
        "floor_edit(room=1, when=e=x, unless=[a, e=y])\n", nullptr,
        "e=x\n!a\n!e=y");

    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "floor_edit(room=1, when=a, x=2)\n", "mod.txt", &manifest)));
    if (manifest.count == 1) {
        const MOD_VALUE *const record = &manifest.calls[0].record;
        CHECK_EQ_INT(record->count, 2);
        CHECK_EQ_STR(record->keys[0], "room");
        CHECK_EQ_STR(record->keys[1], "x");
    }
    Mod_Manifest_Free(&manifest);
}

TEST(reads_the_gates_of_items_and_triggers)
{
    M_CheckCallGates(
        "create_item(tr1:x, name=m, room=1, x=1, y=2, z=3, when=[a, b])\n",
        nullptr, "a\nb");
    M_CheckCallGates(
        "trigger(room=1, x=2, z=3, item=m, unless=a, when=b)\n", nullptr,
        "b\n!a");
}

TEST(reads_the_gates_of_models_and_samples)
{
    M_CheckCallGates(
        "append(\"a.wad2\", slot=1, as=lara, when=a)\n", nullptr, "a");
    M_CheckCallGates(
        "insert(\"a.wad2\", slot=1, unless=[a, b])\n", nullptr, "!a\n!b");
    M_CheckCallGates("static(\"a.wad2\", slot=1, when=a)\n", nullptr, "a");
    M_CheckCallGates(
        "sprite_sequence(\"a.wad2\", slot=1, unless=a)\n", nullptr, "!a");
    M_CheckCallGates(
        "append(\"a.wad2\", slot=1, as=lara, when=e=x)\n", nullptr, "e=x");
    M_CheckCallGates(
        "insert(\"a.wad2\", slot=1, unless=[a, e=y])\n", nullptr, "!a\n!e=y");
    M_CheckCallGates(
        "sample(\"s.wav\", id=1, volume=1, chance=2, pitch=3, range=4,"
        " characteristics=5, when=a)\n",
        nullptr, "a");
}

TEST(rejects_bad_gates)
{
    CHECK_EQ_STR(
        M_Error("floor_edit(room=1, when=1)\n"),
        "mod.txt:1:25: expected a name or a list of names for when");
    CHECK_EQ_STR(
        M_Error("floor_edit(room=1, when=[a, \"b\"])\n"),
        "mod.txt:1:25: expected a name or a list of names for when");
    CHECK_EQ_STR(
        M_Error("floor_edit(when=a, room=1, when=b)\n"),
        "mod.txt:1:28: argument given twice: when");
    CHECK_EQ_STR(
        M_Error("append(\"a.wad2\", slot=1, as=lara, when=1)\n"),
        "mod.txt:1:40: expected a name for when");
    CHECK_EQ_STR(
        M_Error("append(\"a.wad2\", slot=1, as=lara, when=e=)\n"),
        "mod.txt:1:42: expected a value of e");
    CHECK_EQ_STR(
        M_Error("insert(\"a.wad2\", slot=1, when=[e(x)])\n"),
        "mod.txt:1:33: expected '=' before the value of e");
    CHECK_EQ_STR(
        M_Error("floor_edit(room=1, when=e(x))\n"),
        "mod.txt:1:26: expected '=' before the value of e");
    CHECK_EQ_STR(
        M_Error("floor_edit(room=1, when=[a, e=])\n"),
        "mod.txt:1:31: expected a value of e");
    CHECK_EQ_STR(
        M_Error("when(e, x)\n"),
        "mod.txt:1:7: expected '=' before the value of e");
    CHECK_EQ_STR(M_Error("when(e=)\n"), "mod.txt:1:8: expected a value of e");
    CHECK_EQ_STR(
        M_Error("unless(1)\n"), "mod.txt:1:8: expected a name for option");
    CHECK_EQ_STR(
        M_Error("id(\"m\", when=a)\n"), "mod.txt:1:9: unknown argument when");
    CHECK_EQ_STR(
        M_Error("level(\"a.phd\", hash=0x1, unless=a)\n"),
        "mod.txt:1:26: unknown argument unless");
}

TEST(finds_a_missing_option_in_the_gates_of_a_call)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "when(a)\n"
        "floor_edit(room=1, when=a, unless=[b, c])\n",
        "mod.txt", &manifest)));
    char *problem = nullptr;
    const MOD_CALL *const call =
        Mod_Manifest_FindBadGate(&manifest, M_Check, &problem);
    CHECK_NOT_NULL(call);
    if (call != nullptr) {
        CHECK_EQ_INT(call->line, 2);
        CHECK_EQ_STR(problem, "c=");
    }
    Memory_Free(problem);
}

TEST(finds_a_bad_value_in_the_gates_of_a_call)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "insert(\"a.wad2\", slot=1, when=[a, e=z])\n", "mod.txt", &manifest)));
    char *problem = nullptr;
    CHECK_NOT_NULL(Mod_Manifest_FindBadGate(&manifest, M_Check, &problem));
    CHECK_EQ_STR(problem, "e=z");
    Memory_Free(problem);
    Mod_Manifest_Free(&manifest);
}

TEST(holds_the_gates_of_a_call_with_those_of_the_mod)
{
    char *const gates = M_CallGates(
        "create_item(tr1:x, name=m, room=1, x=1, y=2, z=3, unless=c)\n", "a");
    CHECK(Mod_Gates_AllHold(gates, M_IsOn));
    Memory_Free(gates);
    char *const closed =
        M_CallGates("trigger(room=1, x=2, z=3, item=m, when=[a, c])\n", "a");
    CHECK(!Mod_Gates_AllHold(closed, M_IsOn));
    Memory_Free(closed);
}
