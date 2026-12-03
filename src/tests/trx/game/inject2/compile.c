#include <harness/harness.h>

#include <trx/av/image.h>
#include <trx/core/memory.h>
#include <trx/core/utils.h>
#include <trx/game/catalog/manager.h>
#include <trx/game/inject2/compile.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define M_FLOOR_EDIT "floor_edit(room=1, x=2, z=3, fixes=[])\n"
#define M_SAMPLE(name)                                                         \
    "sample(\"a.wav\", as=" name                                               \
    ", volume=1, chance=0, pitch=0, range=0,"                                  \
    " characteristics=0)\n"
#define M_MESH_EDIT(name, gates)                                               \
    "mesh_edit(object=symbol(" name                                            \
    "), mesh=0, centre=[0, 0, 0],"                                             \
    " coll_radius=0, face_edits=[], vertex_edits=[], face_effects=[]" gates    \
    ")\n"

typedef struct {
    char dir[64];
} M_MOD;

static void M_WriteBytes(
    const M_MOD *const mod, const char *const name, const void *const data,
    const size_t size)
{
    char path[160];
    snprintf(path, sizeof(path), "%s/%s", mod->dir, name);
    FILE *const fp = fopen(path, "wb");
    if (fp != nullptr) {
        fwrite(data, 1, size, fp);
        fclose(fp);
    }
}

static void M_WriteFile(
    const M_MOD *const mod, const char *const name, const char *const text)
{
    M_WriteBytes(mod, name, text, strlen(text));
}

static void M_Make(M_MOD *const mod, const char *const manifest)
{
    snprintf(mod->dir, sizeof(mod->dir), "/tmp/trx-compile-XXXXXX");
    CHECK_NOT_NULL(mkdtemp(mod->dir));
    M_WriteFile(mod, "mod.txt", manifest);
}

static void M_Remove(const M_MOD *const mod, const char *const *const names)
{
    char path[160];
    for (int32_t i = 0; names[i] != nullptr; i++) {
        snprintf(path, sizeof(path), "%s/%s", mod->dir, names[i]);
        unlink(path);
    }
    rmdir(mod->dir);
}

// Compiles the manifest and returns the error, or nullptr when it compiles.
static char *M_CompileError(const char *const manifest, const char *const extra)
{
    M_MOD mod;
    M_Make(&mod, manifest);
    if (extra != nullptr) {
        M_WriteFile(&mod, "more.txt", extra);
    }
    INJECT2_PAYLOAD *payloads = nullptr;
    int32_t count = 0;
    char *error = nullptr;
    const RESULT result =
        Inject2_Compile(mod.dir, 1, &payloads, &count, &error);
    if (IS_OK(result)) {
        Inject2_FreePayloads(payloads, count);
    }
    IGNORE(result);
    const char *const names[] = { "mod.txt", "more.txt", nullptr };
    M_Remove(&mod, names);
    return error;
}

static void M_CheckError(
    const char *const manifest, const char *const extra,
    const char *const expected)
{
    char *const error = M_CompileError(manifest, extra);
    if (expected == nullptr) {
        CHECK_NULL(error);
    } else {
        CHECK_NOT_NULL(error);
        if (error != nullptr) {
            if (strstr(error, expected) == nullptr) {
                TEST_FAIL("error \"%s\" lacks \"%s\"", error, expected);
            }
        }
    }
    Memory_Free(error);
}

static void M_CheckSamePayloads(
    const char *const manifest, const char *const expected)
{
    M_MOD mod_a;
    M_MOD mod_b;
    M_Make(&mod_a, manifest);
    M_Make(&mod_b, expected);
    INJECT2_PAYLOAD *payloads_a = nullptr;
    INJECT2_PAYLOAD *payloads_b = nullptr;
    int32_t count_a = 0;
    int32_t count_b = 0;
    CHECK(IS_OK(Inject2_Compile(mod_a.dir, 1, &payloads_a, &count_a, nullptr)));
    CHECK(IS_OK(Inject2_Compile(mod_b.dir, 1, &payloads_b, &count_b, nullptr)));
    CHECK_EQ_INT(count_a, count_b);
    for (int32_t i = 0; i < count_a && i < count_b; i++) {
        CHECK_EQ_INT((int32_t)payloads_a[i].size, (int32_t)payloads_b[i].size);
        CHECK(
            payloads_a[i].size == payloads_b[i].size
            && memcmp(
                   payloads_a[i].data, payloads_b[i].data, payloads_a[i].size)
                == 0);
    }
    Inject2_FreePayloads(payloads_a, count_a);
    Inject2_FreePayloads(payloads_b, count_b);
    const char *const names[] = { "mod.txt", nullptr };
    M_Remove(&mod_a, names);
    M_Remove(&mod_b, names);
}

static void M_CheckPayloadGates(
    const char *const manifest, const char *const *const expected)
{
    M_MOD mod;
    M_Make(&mod, manifest);
    M_WriteFile(&mod, "a.wav", "RIFF");
    INJECT2_PAYLOAD *payloads = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Inject2_Compile(mod.dir, 1, &payloads, &count, nullptr)));
    int32_t expected_count = 0;
    while (expected[expected_count] != nullptr) {
        expected_count++;
    }
    CHECK_EQ_INT(count, expected_count);
    for (int32_t i = 0; i < count && i < expected_count; i++) {
        if (expected[i][0] == '\0') {
            CHECK_NULL(payloads[i].when);
        } else {
            CHECK_EQ_STR(payloads[i].when, expected[i]);
        }
    }
    Inject2_FreePayloads(payloads, count);
    const char *const names[] = { "mod.txt", "a.wav", nullptr };
    M_Remove(&mod, names);
}

static bool M_HasBytes(
    const INJECT2_PAYLOAD *const payload, const void *const bytes,
    const size_t length)
{
    for (size_t i = 0; i + length <= payload->size; i++) {
        if (memcmp(payload->data + i, bytes, length) == 0) {
            return true;
        }
    }
    return false;
}

static bool M_HasText(
    const INJECT2_PAYLOAD *const payload, const char *const text)
{
    return M_HasBytes(payload, text, strlen(text));
}

// Compiles the manifest into one payload and checks that it holds the bytes.
static void M_CheckPayloadBytes(
    const char *const manifest, const void *const bytes, const size_t length)
{
    M_MOD mod;
    M_Make(&mod, manifest);
    INJECT2_PAYLOAD *payloads = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Inject2_Compile(mod.dir, 1, &payloads, &count, nullptr)));
    CHECK_EQ_INT(count, 1);
    CHECK(count == 1 && M_HasBytes(&payloads[0], bytes, length));
    Inject2_FreePayloads(payloads, count);
    const char *const names[] = { "mod.txt", nullptr };
    M_Remove(&mod, names);
}

// Compiles a mod that has an empty wad2 file and a sample, and checks that
// each payload lists the symbols of has[i] and none of lacks[i].
static void M_CheckPayloadSymbols(
    const char *const manifest, const int32_t expected_count,
    const char *const *const has, const char *const *const lacks)
{
    M_MOD mod;
    M_Make(&mod, manifest);
    M_WriteFile(&mod, "a.wav", "RIFF");
    M_WriteBytes(&mod, "c.wad2", "WAD2\0\0\0\0\0", 9);
    INJECT2_PAYLOAD *payloads = nullptr;
    int32_t count = 0;
    char *error = nullptr;
    const RESULT result =
        Inject2_Compile(mod.dir, 1, &payloads, &count, &error);
    if (!IS_OK(result)) {
        TEST_FAIL("compile failed: %s", error);
    }
    IGNORE(result);
    CHECK_EQ_INT(count, expected_count);
    for (int32_t i = 0; i < count && i < expected_count; i++) {
        if (has[i][0] != '\0') {
            CHECK(M_HasText(&payloads[i], has[i]));
        }
        if (lacks[i][0] != '\0') {
            CHECK(!M_HasText(&payloads[i], lacks[i]));
        }
    }
    Memory_Free(error);
    Inject2_FreePayloads(payloads, count);
    const char *const names[] = { "mod.txt", "a.wav", "c.wad2", nullptr };
    M_Remove(&mod, names);
}

static char *M_CompileInputs(const M_MOD *const mod)
{
    INJECT2_PAYLOAD *payloads = nullptr;
    int32_t count = 0;
    char *inputs = nullptr;
    const RESULT result = Inject2_CompileWithInputs(
        mod->dir, 1, &payloads, &count, nullptr, &inputs);
    if (IS_OK(result)) {
        Inject2_FreePayloads(payloads, count);
    }
    IGNORE(result);
    return inputs;
}

static void M_PutLeb(uint8_t *const out, size_t *const size, int64_t value)
{
    bool more = true;
    while (more) {
        const uint8_t byte = value & 0x7F;
        value >>= 7;
        more =
            !((value == 0 && (byte & 0x40) == 0)
              || (value == -1 && (byte & 0x40) != 0));
        out[(*size)++] = byte | (more ? 0x80 : 0);
    }
}

static void M_PutChunk(
    uint8_t *const out, size_t *const size, const char *const id,
    const uint8_t *const body, const size_t body_size)
{
    M_PutLeb(out, size, (int64_t)strlen(id));
    memcpy(out + *size, id, strlen(id));
    *size += strlen(id);
    M_PutLeb(out, size, (int64_t)body_size);
    memcpy(out + *size, body, body_size);
    *size += body_size;
}

// Writes a wad2 file with moveable 1, which has one animation with one
// deactivate command.
static void M_WriteCommandWad(const M_MOD *const mod, const char *const name)
{
    uint8_t command[8];
    size_t command_size = 0;
    const int64_t command_values[] = { 4, 0, 0, 0 };
    for (size_t i = 0; i < ARRAY_SIZE(command_values); i++) {
        M_PutLeb(command, &command_size, command_values[i]);
    }
    uint8_t anim[32];
    size_t anim_size = 0;
    for (int32_t i = 0; i < 6; i++) {
        M_PutLeb(anim, &anim_size, 0);
    }
    M_PutChunk(anim, &anim_size, "W2Cmd2", command, command_size);
    uint8_t moveable[48];
    size_t moveable_size = 0;
    M_PutLeb(moveable, &moveable_size, 1);
    M_PutChunk(moveable, &moveable_size, "W2Ani3", anim, anim_size);
    uint8_t moveables[64];
    size_t moveables_size = 0;
    M_PutChunk(
        moveables, &moveables_size, "W2Moveable", moveable, moveable_size);
    uint8_t wad[96] = "WAD2\0\0\0\0";
    size_t wad_size = 8;
    M_PutChunk(wad, &wad_size, "W2Moveables", moveables, moveables_size);
    M_WriteBytes(mod, name, wad, wad_size);
}

static char *M_CompileWithCommandWad(const char *const manifest)
{
    M_MOD mod;
    M_Make(&mod, manifest);
    M_WriteCommandWad(&mod, "c.wad2");
    INJECT2_PAYLOAD *payloads = nullptr;
    int32_t count = 0;
    char *error = nullptr;
    const RESULT result =
        Inject2_Compile(mod.dir, 1, &payloads, &count, &error);
    if (IS_OK(result)) {
        Inject2_FreePayloads(payloads, count);
    }
    IGNORE(result);
    const char *const names[] = { "mod.txt", "c.wad2", nullptr };
    M_Remove(&mod, names);
    return error;
}

uint64_t Inject2_Compile_GetSourceHash(void)
{
    return 0;
}

RESULT Image_CreateFromMemory(
    const uint8_t *const data, const size_t size, IMAGE **const out_image)
{
    return FAIL("no decoder in this test");
}

void Image_Free(IMAGE *const image)
{
}

CATALOG_ID Catalog_KeyToID(
    const CATALOG_CONTEXT context, const char *const key,
    const CATALOG_ID fallback)
{
    return strcmp(key, "tr1:known") == 0 ? 1 : fallback;
}

int32_t Catalog_IDToSlot(
    const CATALOG_CONTEXT context, const CATALOG_ID id, const int32_t fallback)
{
    return id == 1 ? 7 : fallback;
}

TEST(compiles_a_valid_record)
{
    M_CheckError("id(\"m\")\n" M_FLOOR_EDIT, nullptr, nullptr);
}

TEST(reports_the_line_of_a_record_error)
{
    M_CheckError(
        "id(\"m\")\n\n" M_FLOOR_EDIT "floor_edit(room=1, x=2, z=3)\n", nullptr,
        "mod.txt:4:1: ");
}

TEST(reports_the_file_of_an_included_call)
{
    M_CheckError(
        "id(\"m\")\ninclude(\"more.txt\")\n",
        "# first\nfloor_edit(room=1, x=2, z=3)\n", "more.txt:2:1: ");
}

TEST(rejects_an_unknown_key_of_a_record)
{
    M_CheckError(
        "id(\"m\")\n"
        "floor_edit(room=1, x=2, z=3, fixes=[], angel=100)\n",
        nullptr, "mod.txt:2:1: FloorDataEdit: unknown argument angel");
}

TEST(rejects_an_unknown_key_of_a_nested_record)
{
    M_CheckError(
        "id(\"m\")\n"
        "floor_edit(room=1, x=2, z=3,"
        " fixes=[trig_param(action_type=6, old_param=38, new_param=74,"
        " bogus=1)])\n",
        nullptr, "unknown argument bogus");
}

TEST(rejects_an_unknown_key_of_an_animation_command)
{
    M_CheckError(
        "id(\"m\")\nanim_command_edit(object=1, anim=0,"
        " commands=[move_origin(x=1, y=2, z=3, w=4)])\n",
        nullptr, "mod.txt:2:1: move_origin: unknown argument w");
}

TEST(gates_a_payload_on_all_whens_and_unlesses)
{
    M_MOD mod;
    M_Make(
        &mod,
        "id(\"m\")\nwhen(a.one)\nunless(b.two)\nwhen(c.three)\n" M_FLOOR_EDIT);
    INJECT2_PAYLOAD *payloads = nullptr;
    int32_t count = 0;
    CHECK(IS_OK(Inject2_Compile(mod.dir, 1, &payloads, &count, nullptr)));
    CHECK_EQ_INT(count, 1);
    if (count == 1) {
        CHECK_EQ_STR(payloads[0].when, "a.one\n!b.two\nc.three");
    }
    Inject2_FreePayloads(payloads, count);
    const char *const names[] = { "mod.txt", nullptr };
    M_Remove(&mod, names);
}

TEST(rejects_a_new_name_outside_append)
{
    M_CheckError(
        "id(\"m\")\nsprite_sequence(\"c.wad2\", slot=1, as=tr1:mumy)\n",
        nullptr,
        "mod.txt:2:1: no object is named tr1:mumy; only append can add a name");
}

TEST(names_the_game_whose_catalog_lacks_a_name)
{
    M_CheckError(
        "id(\"m\")\ngame(tr2)\ngame(tr1)\n" M_SAMPLE("missing"), nullptr,
        "mod.txt:4:1: the catalog of tr1 has no slot named missing");
}

TEST(rejects_a_name_that_append_adds_twice)
{
    M_CheckError(
        "id(\"m\")\nappend(\"c.wad2\", slot=1, as=tr1:new)\n"
        "append(\"c.wad2\", slot=2, as=tr1:new)\n",
        nullptr, "mod.txt:3:1: tr1:new is added twice");
}

TEST(rejects_samples_of_one_name_that_are_apart)
{
    M_CheckError(
        "id(\"m\")\n"
        "sample(\"a.wav\", as=tr1:x, volume=1, chance=0, pitch=0, range=0,"
        " characteristics=0)\n"
        "sample(\"b.wav\", as=tr1:y, volume=1, chance=0, pitch=0, range=0,"
        " characteristics=0)\n"
        "sample(\"c.wav\", id=tr1:x, volume=1, chance=0, pitch=0, range=0,"
        " characteristics=0)\n",
        nullptr, "mod.txt:4:1: the samples of tr1:x do not follow each other");
}

TEST(rejects_a_new_sample_name_in_id)
{
    M_CheckError(
        "id(\"m\")\n"
        "sample(\"a.wav\", id=tr1:x, volume=1, chance=0, pitch=0, range=0,"
        " characteristics=0)\n",
        nullptr, "no sample is named tr1:x; only as can add a name");
}

TEST(rejects_a_sample_with_both_id_and_as)
{
    M_CheckError(
        "id(\"m\")\n"
        "sample(\"a.wav\", id=tr1:x, as=tr1:y, volume=1, chance=0, pitch=0,"
        " range=0, characteristics=0)\n",
        nullptr, "give either id or as to a sample");
}

TEST(keeps_the_names_of_objects_and_samples_apart)
{
    char *const error = M_CompileError(
        "id(\"m\")\nappend(\"c.wad2\", slot=1, as=tr1:n)\n"
        "sample(\"a.wav\", as=tr1:n, volume=1, chance=0, pitch=0, range=0,"
        " characteristics=0)\n",
        nullptr);
    CHECK(error == nullptr || strstr(error, "added twice") == nullptr);
    Memory_Free(error);
}

TEST(leaves_out_a_disabled_section_and_a_disabled_mod)
{
    M_CheckError(
        "id(\"m\")\nlevel(\"a.phd\")\ndisabled(\"no "
        "hash\")\nfloor_edit(room=1)\n",
        nullptr, nullptr);
    M_CheckError(
        "id(\"m\")\ndisabled(\"off\")\nfloor_edit(room=1)\n", nullptr, nullptr);
}

TEST(gives_gated_records_a_payload_of_their_own)
{
    const char *const expected[] = { "a.one", "a.one\nb.two\n!c.three",
                                     "a.one\n!d", "a.one\nb.two\n!c.three",
                                     nullptr };
    M_CheckPayloadGates(
        "id(\"m\")\nwhen(a.one)\n" M_FLOOR_EDIT
        "floor_edit(room=2, x=2, z=3, fixes=[], when=b.two, unless=c.three)\n"
        "floor_edit(room=3, x=2, z=3, fixes=[], unless=d)\n"
        "floor_edit(room=4, x=2, z=3, fixes=[], when=b.two, unless=c.three)\n",
        expected);
}

TEST(gives_gated_records_of_a_level_a_payload_of_their_own)
{
    const char *const expected[] = { "", "x", nullptr };
    M_CheckPayloadGates(
        "id(\"m\")\nlevel(\"a.phd\", hash=0x1)\n" M_FLOOR_EDIT
        "floor_edit(room=2, x=2, z=3, fixes=[], when=x)\n",
        expected);
}

TEST(gives_gated_samples_a_payload_of_their_own)
{
    const char *const expected[] = { "", "x\ny", nullptr };
    M_CheckPayloadGates(
        "id(\"m\")\n" M_FLOOR_EDIT
        "sample(\"a.wav\", id=1, volume=1, chance=0, pitch=0, range=0,"
        " characteristics=0, when=[x, y])\n",
        expected);
}

TEST(rejects_an_unknown_key_of_a_gated_record)
{
    M_CheckError(
        "id(\"m\")\nfloor_edit(room=1, x=2, z=3, fixes=[], when=a, "
        "angel=100)\n",
        nullptr, "mod.txt:2:1: FloorDataEdit: unknown argument angel");
}

TEST(keeps_the_order_of_gated_calls)
{
    const char *const expected[] = { "", "x", "", nullptr };
    M_CheckPayloadGates(
        "id(\"m\")\n" M_FLOOR_EDIT
        "floor_edit(room=2, x=2, z=3, fixes=[], when=x)\n"
        "option(a.b, type=bool, default=true)\n" M_FLOOR_EDIT,
        expected);
}

TEST(lists_the_files_that_it_reads)
{
    M_MOD mod;
    M_Make(&mod, "id(\"m\")\ninclude(\"more.txt\")\n" M_SAMPLE("tr1:x"));
    M_WriteFile(&mod, "more.txt", M_FLOOR_EDIT);
    M_WriteFile(&mod, "a.wav", "RIFF");
    char expected[512];
    snprintf(
        expected, sizeof(expected), "%s/mod.txt\n%s/more.txt\n%s/a.wav\n",
        mod.dir, mod.dir, mod.dir);
    char *inputs = M_CompileInputs(&mod);
    CHECK_EQ_STR(inputs, expected);
    Memory_Free(inputs);

    M_WriteFile(
        &mod, "mod.txt", "id(\"m\")\n" M_FLOOR_EDIT "include(\"none.txt\")\n");
    snprintf(
        expected, sizeof(expected), "%s/mod.txt\n%s/none.txt\n", mod.dir,
        mod.dir);
    inputs = M_CompileInputs(&mod);
    CHECK_EQ_STR(inputs, expected);
    Memory_Free(inputs);
    const char *const names[] = { "mod.txt", "more.txt", "a.wav", nullptr };
    M_Remove(&mod, names);
}

TEST(joins_calls_whose_gates_differ_only_in_order)
{
    const char *const expected[] = { "a\nb", nullptr };
    M_CheckPayloadGates(
        "id(\"m\")\n"
        "floor_edit(room=1, x=2, z=3, fixes=[], when=[a, b])\n"
        "floor_edit(room=2, x=2, z=3, fixes=[], when=[b, a])\n",
        expected);
}

TEST(lists_an_object_name_of_another_payload_in_the_symbols)
{
    const char *const has[] = { "tr1:obj", "tr1:obj" };
    const char *const lacks[] = { "", "" };
    M_CheckPayloadSymbols(
        "id(\"m\")\nappend(\"c.wad2\", slot=1, as=tr1:obj)\n" M_MESH_EDIT(
            "tr1:obj", ", when=g"),
        2, has, lacks);
}

TEST(lists_only_the_sample_names_that_a_payload_uses)
{
    const char *const has[] = { "tr1:x", "tr1:y" };
    const char *const lacks[] = { "", "tr1:x" };
    M_CheckPayloadSymbols(
        "id(\"m\")\n" M_SAMPLE("tr1:x") M_SAMPLE("tr1:y")
        "floor_edit(room=1, x=2, z=3, fixes=[named_trig_param(action_type=0,"
        " old_param=0, symbol=symbol(tr1:y))], when=g)\n",
        2, has, lacks);
}

TEST(knows_the_names_of_the_mod_in_each_level)
{
    const char *const has[] = { "tr1:obj", "tr1:obj", "tr1:new" };
    const char *const lacks[] = { "", "tr1:new", "" };
    M_CheckPayloadSymbols(
        "id(\"m\")\nappend(\"c.wad2\", slot=1, as=tr1:obj)\n"
        "level(\"a.phd\", hash=0x1)\n" M_MESH_EDIT("tr1:obj", "")
        "level(\"b.phd\", hash=0x2)\n"
        "append(\"c.wad2\", slot=2, as=tr1:new)\n",
        3, has, lacks);
}

TEST(lets_each_level_add_the_same_name)
{
    const char *const has[] = { "tr1:obj", "tr1:obj", "tr1:obj" };
    const char *const lacks[] = { "", "", "" };
    M_CheckPayloadSymbols(
        "id(\"m\")\nlevel(\"a.phd\", hash=0x1)\nlevel(\"b.phd\", hash=0x2)\n"
        "append(\"c.wad2\", slot=1, as=tr1:obj)\n"
        "level(\"c.phd\", hash=0x3)\n"
        "append(\"c.wad2\", slot=1, as=tr1:obj)\n",
        3, has, lacks);
}

TEST(leaves_the_face_type_out_of_an_edit_that_ignores_it)
{
    M_CheckError(
        "id(\"m\")\nadd_vertex(room=1, x=0, y=0, z=0, lighting=0)\n", nullptr,
        nullptr);
    M_CheckError(
        "id(\"m\")\nadd_vertex(room=1, face_type=textured_quad, x=0, y=0, z=0,"
        " lighting=0)\n",
        nullptr, "unknown argument face_type");
}

TEST(writes_one_record_for_each_face_of_a_list)
{
    M_CheckSamePayloads(
        "id(\"m\")\nset_double_sided(room=1, face_type=textured_quad, faces=[\n"
        "    4, 7\n], double_sided=1)\n",
        "id(\"m\")\nset_double_sided(room=1, face_type=textured_quad, face=4,"
        " double_sided=1)\n"
        "set_double_sided(room=1, face_type=textured_quad, face=7, "
        "double_sided=1)\n");
    M_CheckSamePayloads(
        "id(\"m\")\nreface(room=1, face_type=textured_quad, target_faces=[4, "
        "7],"
        " source_room=2, source_face_type=textured_quad, source_face=3)\n",
        "id(\"m\")\nreface(room=1, face_type=textured_quad, target_face=4,"
        " source_room=2, source_face_type=textured_quad, source_face=3)\n"
        "reface(room=1, face_type=textured_quad, target_face=7,"
        " source_room=2, source_face_type=textured_quad, source_face=3)\n");
}

TEST(rejects_a_face_together_with_a_list_of_faces)
{
    M_CheckError(
        "id(\"m\")\nrotate_face(room=1, face_type=textured_quad, face=1, "
        "faces=[2],"
        " rotations=1)\n",
        nullptr, "rotate_face: give either face or faces");
}

TEST(rejects_an_empty_list_of_faces)
{
    M_CheckError(
        "id(\"m\")\nrotate_face(room=1, face_type=textured_quad, faces=[], "
        "rotations=1)\n",
        nullptr, "rotate_face: faces takes a list of one or more faces");
}

TEST(gives_a_room_face_the_type_of_its_vertex_count)
{
    M_CheckError(
        "id(\"m\")\nadd_face(room=1, source_room=1, source_face=2,"
        " vertices=[1, 2, 3])\n",
        nullptr, nullptr);
    M_CheckError(
        "id(\"m\")\nadd_face(room=1, source_room=1, source_face=2,"
        " vertices=[1, 2])\n",
        nullptr, "add_face: vertices takes 3 or 4 vertices");
    M_CheckError(
        "id(\"m\")\nadd_face(room=1, face_type=textured_quad, source_room=1,"
        " source_face=2, vertices=[1, 2, 3, 4])\n",
        nullptr, "add_face: the number of vertices gives the face type");
}

TEST(rejects_a_face_type_number)
{
    M_CheckError(
        "id(\"m\")\nrotate_face(room=1, face_type=0, face=1, rotations=1)\n",
        nullptr,
        "face_type takes textured_quad, textured_triangle, coloured_quad or"
        " coloured_triangle");
}

TEST(counts_the_growth_of_each_room)
{
    M_CheckError(
        "id(\"m\")\nroom_edit_meta(room=1, num_vertices=1, num_quads=0,"
        " num_triangles=0, num_sprites=0, num_static3ds=0, num_sectors=0)\n",
        nullptr, "room_edit_meta");
    M_CheckError(
        "id(\"m\")\nadd_vertex(room=1, x=0, y=0, z=0, lighting=0)\n"
        "add_face(room=1, source_room=1, source_face=0,"
        " vertices=[0, 1, 2, 3])\n",
        nullptr, nullptr);
}

TEST(rejects_a_room_that_grows_under_two_gates)
{
    M_CheckError(
        "id(\"m\")\nadd_vertex(room=1, x=0, y=0, z=0, lighting=0, when=x)\n"
        "add_vertex(room=2, x=0, y=0, z=0, lighting=0)\n"
        "add_vertex(room=1, x=0, y=0, z=0, lighting=0)\n",
        nullptr, "mod.txt:4:1: room 1 grows under other when= and unless= at");
}

TEST(gives_the_left_out_fields_of_a_mesh_edit_their_defaults)
{
    M_CheckSamePayloads(
        "id(\"m\")\nmesh_edit(object=1, mesh=2, vertex_edits=["
        "vertex_edit(index=1, change=[-2, 0, 0])])\n",
        "id(\"m\")\nmesh_edit(object=1, mesh=2, centre=[0, 0, 0],"
        " coll_radius=0, face_edits=[], vertex_edits=["
        "vertex_edit(index=1, change=[-2, 0, 0])], face_effects=[])\n");
}

TEST(writes_the_commands_of_an_animation_command_edit)
{
    const char *const manifest =
        "id(\"m\")\nanim_command_edit(object=1, anim=9, commands=[\n"
        "    sound_fx(frame=2, effect=7, environment=water),\n"
        "    deactivate(),\n"
        "    move_origin(x=1, y=-2, z=3),\n"
        "])\n";
    const int16_t words[] = { 5, 2, (int16_t)0x8007, 4, 1, 1, -2, 3 };
    const int32_t counts[] = { 9, 8, 3 };
    M_CheckPayloadBytes(manifest, words, sizeof(words));
    M_CheckPayloadBytes(manifest, counts, sizeof(counts));
}

TEST(writes_an_animation_command_edit_without_commands)
{
    const int32_t counts[] = { 4, 0, 0 };
    M_CheckPayloadBytes(
        "id(\"m\")\nanim_command_edit(object=1, anim=4, commands=[])\n", counts,
        sizeof(counts));
}

TEST(rejects_an_animation_command_edit_without_a_list_of_commands)
{
    M_CheckError(
        "id(\"m\")\nanim_command_edit(object=1, anim=0)\n", nullptr,
        "anim_command_edit: commands takes a list");
    M_CheckError(
        "id(\"m\")\nanim_command_edit(object=1, anim=0, commands=1)\n", nullptr,
        "anim_command_edit: commands takes a list");
}

TEST(rejects_an_unknown_animation_command)
{
    const char *const expected =
        "commands: expected move_origin, jump_velocity, attack_ready,"
        " deactivate, sound_fx or effect";
    M_CheckError(
        "id(\"m\")\nanim_command_edit(object=1, anim=0,"
        " commands=[jump(x=1)])\n",
        nullptr, expected);
    M_CheckError(
        "id(\"m\")\nanim_command_edit(object=1, anim=0, commands=[5])\n",
        nullptr, expected);
}

TEST(rejects_the_counts_of_an_animation_command_edit)
{
    M_CheckError(
        "id(\"m\")\nanim_command_edit(object=1, anim=0, raw_count=1,"
        " commands=[deactivate()])\n",
        nullptr, "anim_command_edit: unknown argument raw_count");
}

TEST(rejects_the_calls_of_single_animation_commands)
{
    M_CheckError(
        "id(\"m\")\nanim_sound_fx(frame=1, effect=2)\n", nullptr,
        "anim_sound_fx");
}

TEST(rejects_wad2_animation_commands_with_a_command_edit_in_one_payload)
{
    char *error = M_CompileWithCommandWad(
        "id(\"m\")\nappend(\"c.wad2\", slot=1, as=tr1:new)\n"
        "anim_command_edit(object=2, anim=0, commands=[deactivate()])\n");
    CHECK_NOT_NULL(error);
    if (error != nullptr
        && strstr(error, "move one of them to another mod or section")
            == nullptr) {
        TEST_FAIL("unexpected error \"%s\"", error);
    }
    Memory_Free(error);

    error = M_CompileWithCommandWad(
        "id(\"m\")\nappend(\"c.wad2\", slot=1, as=tr1:new)\n"
        "level(\"a.phd\", hash=0x1)\n"
        "anim_command_edit(object=2, anim=0, commands=[deactivate()])\n");
    CHECK_NULL(error);
    Memory_Free(error);
}

TEST(rejects_a_negative_frame_of_an_animation_command)
{
    M_CheckError(
        "id(\"m\")\nanim_command_edit(object=1, anim=0,"
        " commands=[sound_fx(frame=-1, effect=2)])\n",
        nullptr, "mod.txt:2:1: frame: -1 is negative");
}

TEST(rejects_an_animation_command_value_out_of_range)
{
    M_CheckError(
        "id(\"m\")\nanim_command_edit(object=1, anim=0,"
        " commands=[effect(frame=32768, effect=2)])\n",
        nullptr, "effect: 32768 is out of range");
    M_CheckError(
        "id(\"m\")\nanim_command_edit(object=1, anim=0,"
        " commands=[move_origin(x=0, y=-32769, z=0)])\n",
        nullptr, "move_origin: -32769 is out of range");
    M_CheckError(
        "id(\"m\")\nanim_command_edit(object=1, anim=0,"
        " commands=[sound_fx(frame=32767, effect=2, environment=water)])\n",
        nullptr, nullptr);
}
