#include <trx/game/inject2/manifest.h>

#include <trx/core/memory.h>

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define M_MAX_INCLUDE_DEPTH 4

typedef struct {
    const char *name;
    MOD_ARG_TYPE type;
    bool required;
} M_ARG_SCHEMA;

typedef struct {
    const char *name;
    MOD_VERB verb;
    M_ARG_SCHEMA args[MOD_MAX_ARGS];
} M_VERB_SCHEMA;

typedef struct {
    const char *name;
    const char *block;
    const char *kind;
} M_RECORD_VERB;

typedef struct {
    const char *file_name;
    const char *line_start;
    const char *at;
    int32_t line;
    // How many parentheses or brackets of a record are open. A line break
    // inside them continues the call.
    int32_t nesting;
} M_CURSOR;

// clang-format off
static const M_VERB_SCHEMA m_Verbs[] = {
    { "id", MOD_VERB_ID, {
        { "id", MOD_ARG_STRING, true },
    } },
    { "title", MOD_VERB_TITLE, {
        { "title", MOD_ARG_STRING, true },
    } },
    { "level", MOD_VERB_LEVEL, {
        { "file", MOD_ARG_STRING, true },
        { "hash", MOD_ARG_INT, true },
    } },
    { "option", MOD_VERB_OPTION, {
        { "key", MOD_ARG_NAME, true },
        { "type", MOD_ARG_NAME, true },
        { "default", MOD_ARG_NAME, true },
        { "tab", MOD_ARG_NAME, false },
        { "before", MOD_ARG_NAME, false },
        { "after", MOD_ARG_NAME, false },
    } },
    { "when", MOD_VERB_WHEN, {
        { "option", MOD_ARG_NAME, true },
    } },
    { "unless", MOD_VERB_UNLESS, {
        { "option", MOD_ARG_NAME, true },
    } },
    { "requires", MOD_VERB_REQUIRES, {
        { "id", MOD_ARG_STRING, true },
    } },
    { "create_item", MOD_VERB_CREATE_ITEM, {
        { "type", MOD_ARG_NAME, true },
        { "name", MOD_ARG_NAME, true },
        { "room", MOD_ARG_INT, true },
        { "x", MOD_ARG_INT, true },
        { "y", MOD_ARG_INT, true },
        { "z", MOD_ARG_INT, true },
        { "angle", MOD_ARG_INT, false },
        { "shade", MOD_ARG_INT, false },
        { "flags", MOD_ARG_INT, false },
        { "when", MOD_ARG_NAME, false },
    } },
    { "trigger", MOD_VERB_TRIGGER, {
        { "room", MOD_ARG_INT, true },
        { "x", MOD_ARG_INT, true },
        { "z", MOD_ARG_INT, true },
        { "item", MOD_ARG_NAME, true },
        { "mask", MOD_ARG_INT, false },
        { "timer", MOD_ARG_INT, false },
        { "one_shot", MOD_ARG_INT, false },
        { "when", MOD_ARG_NAME, false },
    } },
    { "insert", MOD_VERB_INSERT, {
        { "file", MOD_ARG_STRING, true },
        { "slot", MOD_ARG_INT, true },
    } },
    { "append", MOD_VERB_APPEND, {
        { "file", MOD_ARG_STRING, true },
        { "slot", MOD_ARG_INT, true },
        { "as", MOD_ARG_SLOT, true },
    } },
    { "static", MOD_VERB_STATIC, {
        { "file", MOD_ARG_STRING, true },
        { "slot", MOD_ARG_INT, true },
        { "as", MOD_ARG_INT, false },
    } },
    { "sprite_sequence", MOD_VERB_SPRITE_SEQUENCE, {
        { "file", MOD_ARG_STRING, true },
        { "slot", MOD_ARG_INT, true },
        { "as", MOD_ARG_SLOT, false },
        { "kind", MOD_ARG_NAME, false },
    } },
    { "sample", MOD_VERB_SAMPLE, {
        { "file", MOD_ARG_STRING, true },
        { "id", MOD_ARG_SLOT, true },
        { "volume", MOD_ARG_INT, true },
        { "chance", MOD_ARG_INT, true },
        { "pitch", MOD_ARG_INT, true },
        { "range", MOD_ARG_INT, true },
        { "characteristics", MOD_ARG_INT, true },
    } },
};

static const M_RECORD_VERB m_RecordVerbs[] = {
    { "floor_edit", "floor_edits", nullptr },
    { "item_pos_edit", "item_pos_edits", nullptr },
    { "camera_edit", "camera_edits", nullptr },
    { "mesh_edit", "mesh_edits", nullptr },
    { "object_3d_edit", "object_3d_edits", nullptr },
    { "texture_edit", "texture_edits", nullptr },
    { "room_edit_meta", "room_edit_meta", nullptr },
    { "frame_edit", "frame_edits", nullptr },
    { "cinematic_frame", "cinematic_frames", nullptr },
    { "palette_entry", "palette", nullptr },
    { "frame_replace", "frame_replace", nullptr },
    { "vis_portal_edit", "vis_portal_edits", nullptr },
    { "sprite_edit", "sprite_edits", nullptr },
    { "obj_type_edit", "obj_type_edits", nullptr },
    { "anim_cmd_edit", "anim_cmd_edits", nullptr },
    { "anim_command", "anim_commands", nullptr },
    { "anim_move_origin", "anim_commands", "move_origin" },
    { "anim_jump_velocity", "anim_commands", "jump_velocity" },
    { "anim_attack_ready", "anim_commands", "attack_ready" },
    { "anim_deactivate", "anim_commands", "deactivate" },
    { "anim_sound_fx", "anim_commands", "sound_fx" },
    { "anim_effect", "anim_commands", "effect" },
    { "anim_frame", "frame_replace", "frame" },
    { "demo_data", "demo_data", nullptr },
    { "item_flag_edit", "item_flag_edits", nullptr },
    { "obj_link_edit", "obj_link_edits", nullptr },
    { "anim_edit", "anim_edits", nullptr },
    { "anim_texture", "anim_textures", nullptr },
    { "anim_texture_add", "anim_texture_adds", nullptr },
    { "mesh_face_edit", "mesh_face_edits", nullptr },
    { "reface", "room_edits", "reface" },
    { "move_face", "room_edits", "move_face" },
    { "move_vertex", "room_edits", "move_vertex" },
    { "rotate_face", "room_edits", "rotate_face" },
    { "add_face", "room_edits", "add_face" },
    { "add_vertex", "room_edits", "add_vertex" },
    { "add_sprite", "room_edits", "add_sprite" },
    { "add_static3d", "room_edits", "add_static3d" },
    { "static3d", "room_edits", "static3d" },
    { "set_vertex_flags", "room_edits", "set_vertex_flags" },
    { "set_double_sided", "room_edits", "set_double_sided" },
    { "set_ps1_semi_transparent", "room_edits", "set_ps1_semi_transparent" },
};
// clang-format on

static int32_t M_Column(const M_CURSOR *const cur)
{
    return (int32_t)(cur->at - cur->line_start) + 1;
}

static RESULT M_Error(
    const M_CURSOR *const cur, const int32_t column, const char *const what,
    const char *const detail)
{
    return FAIL(
        "%s:%d:%d: %s%s%s", cur->file_name, cur->line, column, what,
        detail != nullptr ? " " : "", detail != nullptr ? detail : "");
}

static void M_SkipSpace(M_CURSOR *const cur)
{
    while (*cur->at == ' ' || *cur->at == '\t' || *cur->at == '\r'
           || (cur->nesting > 0 && *cur->at == '\n')) {
        if (*cur->at == '\n') {
            cur->line++;
            cur->line_start = cur->at + 1;
        }
        cur->at++;
    }
}

static bool M_IsNameChar(const char c)
{
    return isalnum((unsigned char)c) || c == '_' || c == ':' || c == '.';
}

static char *M_TakeWord(M_CURSOR *const cur)
{
    const char *const start = cur->at;
    if (*cur->at == '-') {
        cur->at++;
    }
    while (M_IsNameChar(*cur->at)) {
        cur->at++;
    }
    char *const word = Memory_Alloc((size_t)(cur->at - start) + 1);
    memcpy(word, start, (size_t)(cur->at - start));
    return word;
}

static bool M_ParseInteger(const char *const word, int64_t *const out)
{
    const char *p = word;
    bool negative = false;
    if (*p == '-') {
        negative = true;
        p++;
    }
    int base = 10;
    if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) {
        base = 16;
        p += 2;
    }
    if (*p == '\0' || (!isxdigit((unsigned char)*p))) {
        return false;
    }
    uint64_t value = 0;
    for (; *p != '\0'; p++) {
        const int digit = isdigit((unsigned char)*p) ? *p - '0'
            : isxdigit((unsigned char)*p)
            ? tolower((unsigned char)*p) - 'a' + 10
            : 99;
        if (digit >= base) {
            return false;
        }
        value = value * base + digit;
    }
    *out = negative ? -(int64_t)value : (int64_t)value;
    return true;
}

static RESULT M_ParseValue(
    M_CURSOR *const cur, const M_ARG_SCHEMA *const schema, MOD_ARG *const arg)
{
    arg->present = true;
    arg->column = M_Column(cur);
    if (*cur->at == '"') {
        const char *const start = ++cur->at;
        while (*cur->at != '"' && *cur->at != '\0' && *cur->at != '\n') {
            cur->at++;
        }
        if (*cur->at != '"') {
            return M_Error(cur, arg->column, "unterminated string", nullptr);
        }
        if (schema->type != MOD_ARG_STRING) {
            return M_Error(
                cur, arg->column,
                schema->type == MOD_ARG_INT        ? "expected an integer for"
                    : schema->type == MOD_ARG_SLOT ? "expected a slot for"
                                                   : "expected a name for",
                schema->name);
        }
        arg->text = Memory_Alloc((size_t)(cur->at - start) + 1);
        memcpy(arg->text, start, (size_t)(cur->at - start));
        cur->at++;
        return OK;
    }

    char *const word = M_TakeWord(cur);
    if (word[0] == '\0') {
        Memory_Free(word);
        return M_Error(cur, arg->column, "expected a value for", schema->name);
    }
    int64_t number;
    const bool is_int = M_ParseInteger(word, &number);
    if (schema->type == MOD_ARG_INT) {
        if (!is_int) {
            Memory_Free(word);
            return M_Error(
                cur, arg->column, "expected an integer for", schema->name);
        }
        arg->number = number;
        Memory_Free(word);
        return OK;
    }
    if (schema->type == MOD_ARG_SLOT && is_int) {
        arg->number = number;
        Memory_Free(word);
        return OK;
    }
    if (schema->type == MOD_ARG_STRING || is_int) {
        Memory_Free(word);
        return M_Error(
            cur, arg->column,
            schema->type == MOD_ARG_STRING ? "expected a string for"
                                           : "expected a name for",
            schema->name);
    }
    arg->text = word;
    return OK;
}

static void M_FreeValue(MOD_VALUE *const value)
{
    Memory_FreePointer(&value->text);
    for (int32_t i = 0; i < value->count; i++) {
        M_FreeValue(&value->items[i]);
        if (value->keys != nullptr) {
            Memory_FreePointer(&value->keys[i]);
        }
    }
    Memory_FreePointer(&value->items);
    Memory_FreePointer(&value->keys);
    value->count = 0;
}

static RESULT M_ParseGeneric(M_CURSOR *cur, MOD_VALUE *out);

// Reads the arguments of a call up to the closing parenthesis, which the
// cursor passes.
static RESULT M_ParseCallArgs(M_CURSOR *const cur, MOD_VALUE *const call)
{
    int32_t capacity = 0;
    cur->nesting++;
    M_SkipSpace(cur);
    while (*cur->at != ')') {
        M_SkipSpace(cur);
        if (call->count == capacity) {
            capacity = capacity == 0 ? 8 : capacity * 2;
            call->items = Memory_Realloc(
                call->items, sizeof(MOD_VALUE) * (size_t)capacity);
            call->keys =
                Memory_Realloc(call->keys, sizeof(char *) * (size_t)capacity);
        }
        const int32_t i = call->count;
        call->items[i] = (MOD_VALUE) {};
        call->keys[i] = nullptr;
        call->count++;

        const char *const saved = cur->at;
        if (isalpha((unsigned char)*cur->at) || *cur->at == '_') {
            char *const word = M_TakeWord(cur);
            if (*cur->at == '=') {
                cur->at++;
                call->keys[i] = word;
            } else {
                Memory_Free(word);
                cur->at = saved;
            }
        }
        MUST(M_ParseGeneric(cur, &call->items[i]));
        M_SkipSpace(cur);
        if (*cur->at == ',') {
            cur->at++;
            M_SkipSpace(cur);
        } else if (*cur->at != ')') {
            return M_Error(cur, M_Column(cur), "expected ',' or ')'", nullptr);
        }
    }
    cur->nesting--;
    cur->at++;
    return OK;
}

static RESULT M_ParseGeneric(M_CURSOR *const cur, MOD_VALUE *const out)
{
    M_SkipSpace(cur);
    const int32_t column = M_Column(cur);
    if (*cur->at == '"') {
        const char *const start = ++cur->at;
        while (*cur->at != '"' && *cur->at != '\0' && *cur->at != '\n') {
            cur->at++;
        }
        if (*cur->at != '"') {
            return M_Error(cur, column, "unterminated string", nullptr);
        }
        out->type = MOD_VALUE_STRING;
        out->text = Memory_Alloc((size_t)(cur->at - start) + 1);
        memcpy(out->text, start, (size_t)(cur->at - start));
        cur->at++;
        return OK;
    }

    if (*cur->at == '[') {
        cur->at++;
        out->type = MOD_VALUE_LIST;
        int32_t capacity = 0;
        cur->nesting++;
        M_SkipSpace(cur);
        while (*cur->at != ']') {
            if (out->count == capacity) {
                capacity = capacity == 0 ? 8 : capacity * 2;
                out->items = Memory_Realloc(
                    out->items, sizeof(MOD_VALUE) * (size_t)capacity);
            }
            out->items[out->count] = (MOD_VALUE) {};
            out->count++;
            MUST(M_ParseGeneric(cur, &out->items[out->count - 1]));
            M_SkipSpace(cur);
            if (*cur->at == ',') {
                cur->at++;
                M_SkipSpace(cur);
            } else if (*cur->at != ']') {
                return M_Error(
                    cur, M_Column(cur), "expected ',' or ']'", nullptr);
            }
        }
        cur->nesting--;
        cur->at++;
        return OK;
    }

    char *const word = M_TakeWord(cur);
    if (word[0] == '\0') {
        Memory_Free(word);
        return M_Error(cur, column, "expected a value", nullptr);
    }
    int64_t number;
    if (M_ParseInteger(word, &number)) {
        out->type = MOD_VALUE_INT;
        out->number = number;
        Memory_Free(word);
        return OK;
    }
    if (*cur->at == '(') {
        cur->at++;
        out->type = MOD_VALUE_CALL;
        out->text = word;
        return M_ParseCallArgs(cur, out);
    }
    out->type = MOD_VALUE_NAME;
    out->text = word;
    return OK;
}

static const M_ARG_SCHEMA *M_FindArg(
    const M_VERB_SCHEMA *const verb, const char *const name)
{
    for (int32_t i = 0; i < MOD_MAX_ARGS && verb->args[i].name != nullptr;
         i++) {
        if (strcmp(verb->args[i].name, name) == 0) {
            return &verb->args[i];
        }
    }
    return nullptr;
}

static int32_t M_ArgIndex(
    const M_VERB_SCHEMA *const verb, const M_ARG_SCHEMA *const schema)
{
    return (int32_t)(schema - verb->args);
}

static RESULT M_ParseCall(M_CURSOR *const cur, MOD_CALL *const call)
{
    const int32_t verb_column = M_Column(cur);
    char *const verb_name = M_TakeWord(cur);
    const M_VERB_SCHEMA *verb = nullptr;
    for (size_t i = 0; i < sizeof(m_Verbs) / sizeof(m_Verbs[0]); i++) {
        if (strcmp(m_Verbs[i].name, verb_name) == 0) {
            verb = &m_Verbs[i];
        }
    }
    const M_RECORD_VERB *record_verb = nullptr;
    for (size_t i = 0; verb == nullptr
         && i < sizeof(m_RecordVerbs) / sizeof(m_RecordVerbs[0]);
         i++) {
        if (strcmp(m_RecordVerbs[i].name, verb_name) == 0) {
            record_verb = &m_RecordVerbs[i];
        }
    }
    if (record_verb != nullptr) {
        call->verb = MOD_VERB_RECORD;
        call->column = verb_column;
        call->block = record_verb->block;
        call->kind = record_verb->kind;
        call->record =
            (MOD_VALUE) { .type = MOD_VALUE_CALL, .text = verb_name };
        if (*cur->at != '(') {
            return M_Error(
                cur, M_Column(cur), "expected '(' after", record_verb->name);
        }
        cur->at++;
        MUST(M_ParseCallArgs(cur, &call->record));
        M_SkipSpace(cur);
        if (*cur->at != '\0' && *cur->at != '\n' && *cur->at != '#') {
            return M_Error(
                cur, M_Column(cur), "unexpected text after ')'", nullptr);
        }
        return OK;
    }
    if (verb == nullptr) {
        const RESULT result = M_Error(
            cur, verb_column,
            verb_name[0] == '\0' ? "expected a verb" : "unknown verb",
            verb_name[0] == '\0' ? nullptr : verb_name);
        Memory_Free(verb_name);
        return result;
    }
    Memory_Free(verb_name);
    call->verb = verb->verb;
    call->column = verb_column;

    if (*cur->at != '(') {
        return M_Error(cur, M_Column(cur), "expected '(' after", verb->name);
    }
    cur->at++;

    int32_t positional = 0;
    bool keyed = false;
    M_SkipSpace(cur);
    while (*cur->at != ')') {
        M_SkipSpace(cur);
        const int32_t arg_column = M_Column(cur);
        const char *const saved = cur->at;
        char *const word = M_TakeWord(cur);
        const M_ARG_SCHEMA *schema = nullptr;
        if (word[0] != '\0' && *cur->at == '=') {
            schema = M_FindArg(verb, word);
            if (schema == nullptr) {
                const RESULT result =
                    M_Error(cur, arg_column, "unknown argument", word);
                Memory_Free(word);
                return result;
            }
            cur->at++;
            keyed = true;
        } else {
            cur->at = saved;
            if (keyed) {
                Memory_Free(word);
                return M_Error(
                    cur, arg_column, "positional argument after a keyed one",
                    nullptr);
            }
            if (positional >= MOD_MAX_ARGS
                || verb->args[positional].name == nullptr) {
                Memory_Free(word);
                return M_Error(
                    cur, arg_column, "too many arguments for", verb->name);
            }
            schema = &verb->args[positional++];
        }
        Memory_Free(word);

        MOD_ARG *const arg = &call->args[M_ArgIndex(verb, schema)];
        if (arg->present) {
            return M_Error(
                cur, arg_column, "argument given twice:", schema->name);
        }
        MUST(M_ParseValue(cur, schema, arg));

        M_SkipSpace(cur);
        if (*cur->at == ',') {
            cur->at++;
            M_SkipSpace(cur);
        } else if (*cur->at != ')') {
            return M_Error(cur, M_Column(cur), "expected ',' or ')'", nullptr);
        }
    }
    cur->at++;

    for (int32_t i = 0; i < MOD_MAX_ARGS && verb->args[i].name != nullptr;
         i++) {
        if (verb->args[i].required && !call->args[i].present) {
            return M_Error(
                cur, verb_column, "missing argument", verb->args[i].name);
        }
    }

    M_SkipSpace(cur);
    if (*cur->at != '\0' && *cur->at != '\n' && *cur->at != '#') {
        return M_Error(
            cur, M_Column(cur), "unexpected text after ')'", nullptr);
    }
    return OK;
}

static void M_FreeCall(MOD_CALL *const call)
{
    for (int32_t i = 0; i < MOD_MAX_ARGS; i++) {
        Memory_FreePointer(&call->args[i].text);
    }
    M_FreeValue(&call->record);
}

// Makes room for one more call. The capacity is the count rounded up to a
// power of two, with a minimum of eight.
static void M_Reserve(MOD_MANIFEST *const manifest)
{
    const int32_t count = manifest->count;
    if (count == 0 || (count >= 8 && (count & (count - 1)) == 0)) {
        manifest->calls = Memory_Realloc(
            manifest->calls,
            sizeof(MOD_CALL) * (size_t)(count == 0 ? 8 : count * 2));
    }
}

static RESULT M_ParseText(
    const char *const text, const char *const file_name, MOD_READ_FN read,
    void *const user, const int32_t depth, MOD_MANIFEST *const out)
{
    M_CURSOR cur = {
        .file_name = file_name,
        .line_start = text,
        .at = text,
        .line = 1,
    };
    while (*cur.at != '\0') {
        M_SkipSpace(&cur);
        if (strncmp(cur.at, "include(\"", 9) == 0) {
            const int32_t column = M_Column(&cur);
            const char *const start = cur.at + 9;
            const char *end = start;
            while (*end != '"' && *end != '\0' && *end != '\n') {
                end++;
            }
            if (*end != '"' || end[1] != ')') {
                return M_Error(&cur, column, "malformed include", nullptr);
            }
            char *const name = Memory_Alloc((size_t)(end - start) + 1);
            memcpy(name, start, (size_t)(end - start));
            char *included = nullptr;
            RESULT result = OK;
            if (depth >= M_MAX_INCLUDE_DEPTH) {
                result = M_Error(&cur, column, "includes nest too deep", name);
            } else if (read == nullptr || !IS_OK(read(user, name, &included))) {
                result = M_Error(&cur, column, "cannot read", name);
            } else {
                result =
                    M_ParseText(included, name, read, user, depth + 1, out);
            }
            Memory_Free(included);
            Memory_Free(name);
            if (!IS_OK(result)) {
                return result;
            }
            cur.at = end + 2;
        } else if (*cur.at != '\n' && *cur.at != '\0' && *cur.at != '#') {
            M_Reserve(out);
            MOD_CALL *const call = &out->calls[out->count];
            *call = (MOD_CALL) { .line = cur.line };
            const RESULT result = M_ParseCall(&cur, call);
            if (!IS_OK(result)) {
                M_FreeCall(call);
                return result;
            }
            out->count++;
        }
        while (*cur.at != '\n' && *cur.at != '\0') {
            cur.at++;
        }
        if (*cur.at == '\n') {
            cur.at++;
            cur.line++;
            cur.line_start = cur.at;
        }
    }
    return OK;
}

RESULT Mod_Manifest_ParseWithIncludes(
    const char *const text, const char *const file_name, MOD_READ_FN read,
    void *const user, MOD_MANIFEST *const out)
{
    *out = (MOD_MANIFEST) {};
    const RESULT result = M_ParseText(text, file_name, read, user, 0, out);
    if (!IS_OK(result)) {
        Mod_Manifest_Free(out);
    }
    return result;
}

RESULT Mod_Manifest_Parse(
    const char *const text, const char *const file_name,
    MOD_MANIFEST *const out)
{
    return Mod_Manifest_ParseWithIncludes(
        text, file_name, nullptr, nullptr, out);
}

void Mod_Manifest_Free(MOD_MANIFEST *const manifest)
{
    for (int32_t i = 0; i < manifest->count; i++) {
        M_FreeCall(&manifest->calls[i]);
    }
    Memory_FreePointer(&manifest->calls);
    manifest->count = 0;
}

const MOD_ARG *Mod_Call_Get(const MOD_CALL *const call, const char *const name)
{
    for (size_t i = 0; i < sizeof(m_Verbs) / sizeof(m_Verbs[0]); i++) {
        if (m_Verbs[i].verb != call->verb) {
            continue;
        }
        const M_ARG_SCHEMA *const schema = M_FindArg(&m_Verbs[i], name);
        if (schema == nullptr) {
            return nullptr;
        }
        const MOD_ARG *const arg = &call->args[M_ArgIndex(&m_Verbs[i], schema)];
        return arg->present ? arg : nullptr;
    }
    return nullptr;
}
