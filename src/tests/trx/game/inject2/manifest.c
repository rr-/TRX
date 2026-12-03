#include <harness/harness.h>

#include <trx/core/memory.h>
#include <trx/game/inject2/manifest.h>

#include <string.h>

typedef struct {
    const char *name;
    const char *text;
} M_FILE;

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
    CHECK_EQ_STR(Mod_Call_Get(item, "type")->text, "tr1:mummy");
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
        "mod.txt:1:23: expected a name for item");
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
        "floor_edit(room_index=59, x=1, z=-2, fixes=[trig_param("
        "action_type=6, old_param=38), music_one_shot()])\n"
        "reface(room_index=0, source_index=0x11)\n"
        "mesh_edit(model_id=static3d(14), centre=[0, -1, 2], face_edits=[])\n"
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
        "frame_replace(model_id=7, anims=[\n"
        "    anim(anim_id=0, frames=[\n"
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
    CHECK_NOT_NULL(M_Error("floor_edit(room_index=1,\n x=2\n"));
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
        "anim_sound_fx(frame_num=2, effect_num=162, environment=water)\n"
        "anim_deactivate()\n"
        "anim_frame(model_id=7, anim_id=1, bounds=[-1, 1, -2, 2, -3, 3],"
        " offset=[0, 4, 0], mesh_rots=[5, 6])\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 3);
    CHECK_EQ_STR(manifest.calls[0].block, "anim_commands");
    CHECK_EQ_STR(manifest.calls[0].kind, "sound_fx");
    CHECK_EQ_STR(manifest.calls[0].record.items[2].text, "water");
    CHECK_EQ_STR(manifest.calls[1].kind, "deactivate");
    CHECK_EQ_STR(manifest.calls[2].block, "frame_replace");
    CHECK_EQ_STR(manifest.calls[2].kind, "frame");
    CHECK_EQ_INT(manifest.calls[2].record.items[2].count, 6);
    Mod_Manifest_Free(&manifest);
}

TEST(reads_the_name_of_a_file_of_words)
{
    MOD_MANIFEST manifest;
    CHECK(IS_OK(Mod_Manifest_Parse(
        "demo_data(\"demo_data.bin\")\n"
        "anim_command(\"anim_commands.bin\")\n",
        "mod.txt", &manifest)));
    CHECK_EQ_INT(manifest.count, 2);
    CHECK_EQ_STR(manifest.calls[0].block, "demo_data");
    CHECK_EQ_STR(manifest.calls[1].block, "anim_commands");
    Mod_Manifest_Free(&manifest);
}

TEST(reads_an_included_file_in_place)
{
    M_FILE file = {
        .name = "edits.txt",
        .text = "# edits\nitem_pos_edit(index=1)\nitem_pos_edit(index=2)\n",
    };
    MOD_MANIFEST manifest;
    const RESULT result = Mod_Manifest_ParseWithIncludes(
        "id(\"a\")\ninclude(\"edits.txt\")\ntitle(\"t\")\n", "mod.txt",
        M_ReadFile, &file, &manifest);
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
    M_FILE file = { .name = "bad.txt", .text = "item_pos_edit(index=)\n" };
    MOD_MANIFEST manifest;
    const RESULT result = Mod_Manifest_ParseWithIncludes(
        "include(\"bad.txt\")\n", "mod.txt", M_ReadFile, &file, &manifest);
    CHECK(!IS_OK(result));
    CHECK_EQ_STR(result.msg, "bad.txt:1:21: expected a value");
    IGNORE(result);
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
