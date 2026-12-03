#include <trx/game/inject2/manifest.h>

#include <trx/core/memory.h>
#include <trx/core/strings.h>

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
    // The game whose calls are kept, or 0 for every game.
    int32_t game;
    // Whether the calls that follow apply in that game.
    bool is_active;
    bool has_game;
    bool has_match;
} M_SCOPE;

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
        { "hash", MOD_ARG_INT, false },
    } },
    { "game", MOD_VERB_GAME, {
        { "game", MOD_ARG_NAME, true },
    } },
    { "disabled", MOD_VERB_DISABLED, {
        { "reason", MOD_ARG_STRING, true },
    } },
    { "option", MOD_VERB_OPTION, {
        { "key", MOD_ARG_NAME, true },
        { "type", MOD_ARG_NAME, true },
        { "default", MOD_ARG_VALUE, true },
        { "min", MOD_ARG_INT, false },
        { "max", MOD_ARG_INT, false },
        { "values", MOD_ARG_LIST, false },
        { "tab", MOD_ARG_NAME, false },
        { "before", MOD_ARG_NAME, false },
        { "after", MOD_ARG_NAME, false },
    } },
    { "when", MOD_VERB_WHEN, {
        { "option", MOD_ARG_NAME, true },
        { "value", MOD_ARG_NAME, false },
    } },
    { "unless", MOD_VERB_UNLESS, {
        { "option", MOD_ARG_NAME, true },
        { "value", MOD_ARG_NAME, false },
    } },
    { "requires", MOD_VERB_REQUIRES, {
        { "id", MOD_ARG_STRING, true },
    } },
    { "script", MOD_VERB_SCRIPT, {
        { "file", MOD_ARG_STRING, true },
    } },
    { "shader", MOD_VERB_SHADER, {
        { "hook", MOD_ARG_NAME, true },
        { "file", MOD_ARG_STRING, true },
        { "order", MOD_ARG_INT, false },
        { "when", MOD_ARG_NAMES, false },
        { "unless", MOD_ARG_NAMES, false },
    } },
    { "create_item", MOD_VERB_CREATE_ITEM, {
        { "object", MOD_ARG_NAME, true },
        { "name", MOD_ARG_NAME, true },
        { "room", MOD_ARG_INT, true },
        { "x", MOD_ARG_INT, true },
        { "y", MOD_ARG_INT, true },
        { "z", MOD_ARG_INT, true },
        { "angle", MOD_ARG_INT, false },
        { "shade", MOD_ARG_INT, false },
        { "flags", MOD_ARG_INT, false },
        { "when", MOD_ARG_NAMES, false },
        { "unless", MOD_ARG_NAMES, false },
    } },
    { "trigger", MOD_VERB_TRIGGER, {
        { "room", MOD_ARG_INT, true },
        { "x", MOD_ARG_INT, true },
        { "z", MOD_ARG_INT, true },
        { "item", MOD_ARG_NAME, true },
        { "mask", MOD_ARG_INT, false },
        { "timer", MOD_ARG_INT, false },
        { "one_shot", MOD_ARG_INT, false },
        { "when", MOD_ARG_NAMES, false },
        { "unless", MOD_ARG_NAMES, false },
    } },
    { "insert", MOD_VERB_INSERT, {
        { "file", MOD_ARG_STRING, true },
        { "slot", MOD_ARG_INT, true },
        { "when", MOD_ARG_NAMES, false },
        { "unless", MOD_ARG_NAMES, false },
    } },
    { "append", MOD_VERB_APPEND, {
        { "file", MOD_ARG_STRING, true },
        { "slot", MOD_ARG_INT, true },
        { "as", MOD_ARG_SLOT, true },
        { "when", MOD_ARG_NAMES, false },
        { "unless", MOD_ARG_NAMES, false },
    } },
    { "static", MOD_VERB_STATIC, {
        { "file", MOD_ARG_STRING, true },
        { "slot", MOD_ARG_INT, true },
        { "as", MOD_ARG_INT, false },
        { "when", MOD_ARG_NAMES, false },
        { "unless", MOD_ARG_NAMES, false },
    } },
    { "sprite_sequence", MOD_VERB_SPRITE_SEQUENCE, {
        { "file", MOD_ARG_STRING, true },
        { "slot", MOD_ARG_INT, true },
        { "as", MOD_ARG_SLOT, false },
        { "kind", MOD_ARG_NAME, false },
        { "when", MOD_ARG_NAMES, false },
        { "unless", MOD_ARG_NAMES, false },
    } },
    { "sample", MOD_VERB_SAMPLE, {
        { "file", MOD_ARG_STRING, true },
        { "id", MOD_ARG_SLOT, false },
        { "volume", MOD_ARG_INT, true },
        { "chance", MOD_ARG_INT, true },
        { "pitch", MOD_ARG_INT, true },
        { "range", MOD_ARG_INT, true },
        { "characteristics", MOD_ARG_INT, true },
        { "as", MOD_ARG_SLOT, false },
        { "when", MOD_ARG_NAMES, false },
        { "unless", MOD_ARG_NAMES, false },
    } },
};

static const M_RECORD_VERB m_RecordVerbs[] = {
    { "floor_edit", "floor_edits", nullptr },
    { "item_pos_edit", "item_pos_edits", nullptr },
    { "camera_edit", "camera_edits", nullptr },
    { "mesh_edit", "mesh_edits", nullptr },
    { "object_3d_edit", "object_3d_edits", nullptr },
    { "texture_edit", "texture_edits", nullptr },
    { "frame_edit", "frame_edits", nullptr },
    { "cinematic_frame", "cinematic_frames", nullptr },
    { "palette_entry", "palette", nullptr },
    { "frame_replace", "frame_replace", nullptr },
    { "vis_portal_edit", "vis_portal_edits", nullptr },
    { "sprite_edit", "sprite_edits", nullptr },
    { "object_type_edit", "obj_type_edits", nullptr },
    { "anim_command_edit", "anim_cmd_edits", nullptr },
    { "anim_frame", "frame_replace", "frame" },
    { "demo_data", "demo_data", nullptr },
    { "item_flag_edit", "item_flag_edits", nullptr },
    { "object_link_edit", "obj_link_edits", nullptr },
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

static int32_t M_GetGame(const char *const name)
{
    if (strlen(name) == 3 && strncmp(name, "tr", 2) == 0 && name[2] >= '1'
        && name[2] <= '4') {
        return name[2] - '0';
    }
    return 0;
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

// Reads the "=value" that may follow the name of an enum option in a gate,
// and appends it to the name.
static RESULT M_TakeGateValue(M_CURSOR *const cur, char **const name)
{
    if (*cur->at == '(') {
        return M_Error(
            cur, M_Column(cur), "expected '=' before the value of", *name);
    }
    if (*cur->at != '=') {
        return OK;
    }
    cur->at++;
    const int32_t column = M_Column(cur);
    char *const value = M_TakeWord(cur);
    if (value[0] == '\0') {
        Memory_Free(value);
        return M_Error(cur, column, "expected a value of", *name);
    }
    char *const gate = String_Format("%s=%s", *name, value);
    Memory_Free(value);
    Memory_Free(*name);
    *name = gate;
    return OK;
}

static RESULT M_ParseList(
    M_CURSOR *const cur, const bool is_gate, MOD_ARG *const arg)
{
    if (*cur->at != '[') {
        return M_Error(cur, arg->column, "expected '[' for a list", nullptr);
    }
    cur->at++;
    arg->text = Memory_DupStr("");
    while (true) {
        M_SkipSpace(cur);
        const int32_t column = M_Column(cur);
        char *word = M_TakeWord(cur);
        if (word[0] == '\0') {
            Memory_Free(word);
            return M_Error(cur, column, "expected a name in the list", nullptr);
        }
        if (is_gate) {
            const RESULT result = M_TakeGateValue(cur, &word);
            if (!IS_OK(result)) {
                Memory_Free(word);
                return result;
            }
        }
        char *const joined = arg->text[0] == '\0'
            ? Memory_DupStr(word)
            : String_Format("%s\n%s", arg->text, word);
        Memory_Free(word);
        Memory_Free(arg->text);
        arg->text = joined;
        M_SkipSpace(cur);
        if (*cur->at == ']') {
            cur->at++;
            return OK;
        }
        if (*cur->at != ',') {
            return M_Error(cur, M_Column(cur), "expected ',' or ']'", nullptr);
        }
        cur->at++;
    }
}

static RESULT M_ParseValue(
    M_CURSOR *const cur, const M_ARG_SCHEMA *const schema, MOD_ARG *const arg)
{
    arg->present = true;
    arg->column = M_Column(cur);
    if (schema->type == MOD_ARG_NAMES && *cur->at == '[') {
        return M_ParseList(cur, true, arg);
    }
    if (schema->type == MOD_ARG_LIST) {
        return M_ParseList(cur, false, arg);
    }
    if (*cur->at == '"') {
        const char *const start = ++cur->at;
        while (*cur->at != '"' && *cur->at != '\0' && *cur->at != '\n') {
            cur->at++;
        }
        if (*cur->at != '"') {
            return M_Error(cur, arg->column, "unterminated string", nullptr);
        }
        if (schema->type == MOD_ARG_NAME) {
            return FAIL(
                "%s:%d:%d: expected a name for %s, written without quotes: "
                "%.*s",
                cur->file_name, cur->line, arg->column, schema->name,
                (int)(cur->at - start), start);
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

    char *word = M_TakeWord(cur);
    if (word[0] == '\0') {
        Memory_Free(word);
        return M_Error(cur, arg->column, "expected a value for", schema->name);
    }
    if (schema->type == MOD_ARG_NAMES) {
        const RESULT result = M_TakeGateValue(cur, &word);
        if (!IS_OK(result)) {
            Memory_Free(word);
            return result;
        }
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
    if (schema->type == MOD_ARG_VALUE) {
        arg->number = is_int ? number : 0;
        arg->text = word;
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

static RESULT M_ParseGate(
    M_CURSOR *const cur, const char *const key, const int32_t column,
    MOD_VALUE *const out)
{
    out->type = MOD_VALUE_NAME;
    out->text = M_TakeWord(cur);
    int64_t number;
    if (out->text[0] == '\0' || M_ParseInteger(out->text, &number)) {
        return M_Error(
            cur, column, "expected a name or a list of names for", key);
    }
    return M_TakeGateValue(cur, &out->text);
}

// Reads the value of when= or unless=: one gate or a list of gates. A gate is
// the name of an option, or the name of an enum option, "=" and a value, such
// as ui.menu_system=flat.
static RESULT M_ParseGates(
    M_CURSOR *const cur, const char *const key, MOD_VALUE *const out)
{
    const int32_t column = M_Column(cur);
    if (*cur->at != '[') {
        return M_ParseGate(cur, key, column, out);
    }
    cur->at++;
    out->type = MOD_VALUE_LIST;
    int32_t capacity = 0;
    cur->nesting++;
    M_SkipSpace(cur);
    while (true) {
        if (out->count == capacity) {
            capacity = capacity == 0 ? 8 : capacity * 2;
            out->items = Memory_Realloc(
                out->items, sizeof(MOD_VALUE) * (size_t)capacity);
        }
        out->items[out->count] = (MOD_VALUE) {};
        out->count++;
        MUST(M_ParseGate(cur, key, column, &out->items[out->count - 1]));
        M_SkipSpace(cur);
        if (*cur->at == ']') {
            break;
        }
        if (*cur->at != ',') {
            return M_Error(cur, M_Column(cur), "expected ',' or ']'", nullptr);
        }
        cur->at++;
        M_SkipSpace(cur);
    }
    cur->nesting--;
    cur->at++;
    return OK;
}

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
        const int32_t key_column = M_Column(cur);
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
        const char *const key = call->keys[i];
        const bool is_gate = cur->nesting == 1 && key != nullptr
            && (strcmp(key, "when") == 0 || strcmp(key, "unless") == 0);
        for (int32_t j = 0; is_gate && j < i; j++) {
            if (call->keys[j] != nullptr && strcmp(call->keys[j], key) == 0) {
                return M_Error(cur, key_column, "argument given twice:", key);
            }
        }
        M_SkipSpace(cur);
        if (is_gate) {
            MUST(M_ParseGates(cur, key, &call->items[i]));
        } else {
            MUST(M_ParseGeneric(cur, &call->items[i]));
        }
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

static bool M_IsListed(const char *const list, const char *const name)
{
    const size_t length = strlen(name);
    const char *at = list;
    while (at != nullptr) {
        const char *const end = strchr(at, '\n');
        const size_t size = end != nullptr ? (size_t)(end - at) : strlen(at);
        if (size == length && strncmp(at, name, length) == 0) {
            return true;
        }
        at = end != nullptr ? end + 1 : nullptr;
    }
    return false;
}

static RESULT M_CheckOption(
    const M_CURSOR *const cur, const MOD_CALL *const call)
{
    const MOD_ARG *const type = Mod_Call_Get(call, "type");
    const MOD_ARG *const fallback = Mod_Call_Get(call, "default");
    const MOD_ARG *const min = Mod_Call_Get(call, "min");
    const MOD_ARG *const max = Mod_Call_Get(call, "max");
    const MOD_ARG *const values = Mod_Call_Get(call, "values");
    const bool is_bool = strcmp(type->text, "bool") == 0;
    const bool is_int = strcmp(type->text, "int") == 0;
    const bool is_enum = strcmp(type->text, "enum") == 0;
    int64_t number = 0;
    if (!is_bool && !is_int && !is_enum) {
        return M_Error(
            cur, type->column, "expected bool, int or enum for", "type");
    }
    if (!is_int && (min != nullptr || max != nullptr)) {
        return M_Error(
            cur, (min != nullptr ? min : max)->column,
            "only an int option takes", min != nullptr ? "min" : "max");
    }
    if (!is_enum && values != nullptr) {
        return M_Error(
            cur, values->column, "only an enum option takes", "values");
    }
    if (is_bool && strcmp(fallback->text, "true") != 0
        && strcmp(fallback->text, "false") != 0) {
        return M_Error(
            cur, fallback->column, "expected true or false for", "default");
    }
    if (is_int && !M_ParseInteger(fallback->text, &number)) {
        return M_Error(
            cur, fallback->column, "expected an integer for", "default");
    }
    if (is_int && (number < INT32_MIN || number > INT32_MAX)) {
        return M_Error(
            cur, fallback->column, "expected a 32-bit integer for", "default");
    }
    for (int32_t i = 0; is_int && i < 2; i++) {
        const MOD_ARG *const bound = i == 0 ? min : max;
        if (bound != nullptr
            && (bound->number < INT32_MIN || bound->number > INT32_MAX)) {
            return M_Error(
                cur, bound->column, "expected a 32-bit integer for",
                i == 0 ? "min" : "max");
        }
    }
    if (min != nullptr && max != nullptr && min->number > max->number) {
        return M_Error(cur, max->column, "max is less than", "min");
    }
    if (is_int
        && ((min != nullptr && number < min->number)
            || (max != nullptr && number > max->number))) {
        return M_Error(
            cur, fallback->column, "the default is out of the range of",
            "min and max");
    }
    if (is_enum && values == nullptr) {
        return M_Error(cur, call->column, "missing argument", "values");
    }
    if (is_enum && !M_IsListed(values->text, fallback->text)) {
        return M_Error(
            cur, fallback->column, "the default is not one of", "values");
    }
    return OK;
}

static void M_AddGate(
    MOD_CALL *const call, const char *const name, const size_t size,
    const bool negated)
{
    char *const gate = Memory_Alloc(size + (negated ? 2 : 1));
    if (negated) {
        gate[0] = '!';
    }
    memcpy(gate + (negated ? 1 : 0), name, size);
    call->gates = Memory_Realloc(
        call->gates, sizeof(char *) * (size_t)(call->gate_count + 1));
    call->gates[call->gate_count++] = gate;
}

static void M_AddGates(
    MOD_CALL *const call, const MOD_ARG *const arg, const bool negated)
{
    const char *at = arg != nullptr ? arg->text : nullptr;
    while (at != nullptr) {
        const char *const end = strchr(at, '\n');
        M_AddGate(
            call, at, end != nullptr ? (size_t)(end - at) : strlen(at),
            negated);
        at = end != nullptr ? end + 1 : nullptr;
    }
}

// Moves the when= and unless= arguments of a record call to the gates of the
// call.
static void M_TakeRecordGates(MOD_CALL *const call)
{
    MOD_VALUE *const record = &call->record;
    int32_t kept = 0;
    for (int32_t i = 0; i < record->count; i++) {
        const char *const key = record->keys[i];
        if (key == nullptr
            || (strcmp(key, "when") != 0 && strcmp(key, "unless") != 0)) {
            record->items[kept] = record->items[i];
            record->keys[kept++] = record->keys[i];
            continue;
        }
        const bool negated = strcmp(key, "unless") == 0;
        MOD_VALUE *const value = &record->items[i];
        const int32_t count = value->type == MOD_VALUE_LIST ? value->count : 1;
        for (int32_t j = 0; j < count; j++) {
            const MOD_VALUE *const gate =
                value->type == MOD_VALUE_LIST ? &value->items[j] : value;
            M_AddGate(call, gate->text, strlen(gate->text), negated);
        }
        M_FreeValue(value);
        Memory_Free(record->keys[i]);
    }
    record->count = kept;
}

// Reads the arguments of a call up to the closing parenthesis, which the
// cursor passes.
static RESULT M_ParseArgs(
    M_CURSOR *const cur, const M_VERB_SCHEMA *const verb, MOD_CALL *const call)
{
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
    return OK;
}

// Reads the argument of when(...) or unless(...) up to the closing
// parenthesis: the name of an option, or the name of an enum option, "=" and
// a value.
static RESULT M_ParseGateArgs(M_CURSOR *const cur, MOD_CALL *const call)
{
    M_SkipSpace(cur);
    const int32_t column = M_Column(cur);
    char *const name = M_TakeWord(cur);
    int64_t number;
    if (name[0] == '\0' || M_ParseInteger(name, &number)) {
        Memory_Free(name);
        return M_Error(cur, column, "expected a name for", "option");
    }
    call->args[0] =
        (MOD_ARG) { .present = true, .column = column, .text = name };
    if (*cur->at == '=') {
        cur->at++;
        const int32_t value_column = M_Column(cur);
        char *const value = M_TakeWord(cur);
        if (value[0] == '\0') {
            Memory_Free(value);
            return M_Error(cur, value_column, "expected a value of", name);
        }
        call->args[1] = (MOD_ARG) { .present = true,
                                    .column = value_column,
                                    .text = value };
    }
    M_SkipSpace(cur);
    if (*cur->at == ',' || *cur->at == '(') {
        return M_Error(
            cur, M_Column(cur), "expected '=' before the value of", name);
    }
    if (*cur->at != ')') {
        return M_Error(cur, M_Column(cur), "expected ')'", nullptr);
    }
    cur->at++;
    return OK;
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
        M_TakeRecordGates(call);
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
    if (call->verb == MOD_VERB_WHEN || call->verb == MOD_VERB_UNLESS) {
        MUST(M_ParseGateArgs(cur, call));
    } else {
        MUST(M_ParseArgs(cur, verb, call));
    }

    for (int32_t i = 0; i < MOD_MAX_ARGS && verb->args[i].name != nullptr;
         i++) {
        if (verb->args[i].required && !call->args[i].present) {
            return M_Error(
                cur, verb_column, "missing argument", verb->args[i].name);
        }
    }
    if (call->verb == MOD_VERB_OPTION) {
        MUST(M_CheckOption(cur, call));
    }
    if (call->verb == MOD_VERB_GAME && M_GetGame(call->args[0].text) == 0) {
        return M_Error(
            cur, call->args[0].column, "unknown game", call->args[0].text);
    }
    M_AddGates(call, Mod_Call_Get(call, "when"), false);
    M_AddGates(call, Mod_Call_Get(call, "unless"), true);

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
    for (int32_t i = 0; i < call->gate_count; i++) {
        Memory_Free(call->gates[i]);
    }
    Memory_FreePointer(&call->gates);
    call->gate_count = 0;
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

static const char *M_AddFile(
    MOD_MANIFEST *const manifest, const char *const name)
{
    for (int32_t i = 0; i < manifest->file_count; i++) {
        if (strcmp(manifest->files[i], name) == 0) {
            return manifest->files[i];
        }
    }
    manifest->files = Memory_Realloc(
        manifest->files, sizeof(char *) * (size_t)(manifest->file_count + 1));
    manifest->files[manifest->file_count] = Memory_DupStr(name);
    return manifest->files[manifest->file_count++];
}

static RESULT M_ParseText(
    const char *const text, const char *const file_name, MOD_READ_FN read,
    void *const user, const int32_t depth, M_SCOPE *const scope,
    MOD_MANIFEST *const out)
{
    M_CURSOR cur = {
        .file_name = file_name,
        .line_start = text,
        .at = text,
        .line = 1,
    };
    while (*cur.at != '\0') {
        M_SkipSpace(&cur);
        // Skips the lines of other games, unchecked, up to the next game(...).
        const bool is_skipped =
            !scope->is_active && strncmp(cur.at, "game(", 5) != 0;
        if (!is_skipped && strncmp(cur.at, "include(\"", 9) == 0) {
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
            const char *const slash = strchr(file_name, '/');
            const size_t prefix =
                slash != nullptr ? (size_t)(slash - file_name) + 1 : 0;
            char *const label = Memory_Alloc(prefix + strlen(name) + 1);
            memcpy(label, file_name, prefix);
            strcpy(label + prefix, name);
            RESULT result = OK;
            if (depth >= M_MAX_INCLUDE_DEPTH) {
                result = M_Error(&cur, column, "includes nest too deep", name);
            } else if (read == nullptr || !IS_OK(read(user, name, &included))) {
                result = M_Error(&cur, column, "cannot read", name);
            } else {
                result = M_ParseText(
                    included, label, read, user, depth + 1, scope, out);
            }
            Memory_Free(label);
            Memory_Free(included);
            Memory_Free(name);
            if (!IS_OK(result)) {
                return result;
            }
            cur.at = end + 2;
        } else if (
            !is_skipped && *cur.at != '\n' && *cur.at != '\0'
            && *cur.at != '#') {
            M_Reserve(out);
            MOD_CALL *const call = &out->calls[out->count];
            *call = (MOD_CALL) {
                .file = M_AddFile(out, file_name),
                .line = cur.line,
            };
            const RESULT result = M_ParseCall(&cur, call);
            if (!IS_OK(result)) {
                M_FreeCall(call);
                return result;
            }
            if (call->verb == MOD_VERB_GAME && depth > 0) {
                const RESULT error = FAIL(
                    "%s:%d:%d: game(...) only goes in mod.txt", file_name,
                    call->line, call->column);
                M_FreeCall(call);
                return error;
            }
            if (call->verb == MOD_VERB_GAME) {
                const int32_t game = M_GetGame(call->args[0].text);
                scope->has_game = true;
                scope->is_active = scope->game == 0 || scope->game == game;
                scope->has_match |= scope->is_active;
            }
            if (scope->is_active) {
                out->count++;
            } else {
                M_FreeCall(call);
            }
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

static RESULT M_CheckLevels(const MOD_MANIFEST *const manifest)
{
    bool is_in_level = false;
    for (int32_t i = 0; i < manifest->count; i++) {
        const MOD_CALL *const call = &manifest->calls[i];
        if (call->verb == MOD_VERB_GAME) {
            is_in_level = false;
        }
        if ((call->verb == MOD_VERB_SCRIPT || call->verb == MOD_VERB_SHADER)
            && is_in_level) {
            return FAIL(
                "%s:%d:%d: %s belongs before the first level", call->file,
                call->line, call->column,
                call->verb == MOD_VERB_SCRIPT ? "script" : "shader");
        }
        if (call->verb != MOD_VERB_LEVEL) {
            continue;
        }
        is_in_level = true;
        const MOD_ARG *const hash = Mod_Call_Get(call, "hash");
        if (hash != nullptr && hash->number == 0) {
            return FAIL(
                "%s:%d:%d: hash 0 is not a level hash; use disabled(...)",
                call->file, call->line, call->column);
        }
        if (hash != nullptr) {
            continue;
        }
        const int32_t end = Mod_Manifest_GetSectionEnd(manifest, i);
        if (Mod_Manifest_FindDisabled(manifest, i, end) == nullptr) {
            return FAIL(
                "%s:%d:%d: level needs a hash, or disabled(...) in its "
                "section",
                call->file, call->line, call->column);
        }
    }
    return OK;
}

// Drops the game(...) calls and moves the calls that apply to every level
// before the first level header, keeping the order of each group. A game(...)
// call ends the level section that it is in. A manifest for another game keeps
// no calls.
static void M_KeepGame(MOD_MANIFEST *const manifest, const bool is_other_game)
{
    manifest->is_other_game = is_other_game;
    MOD_CALL *const sorted =
        Memory_Alloc(sizeof(MOD_CALL) * (size_t)(manifest->count + 1));
    int32_t count = 0;
    for (int32_t pass = 0; pass < 2; pass++) {
        bool is_in_level = false;
        for (int32_t i = 0; i < manifest->count; i++) {
            MOD_CALL *const call = &manifest->calls[i];
            if (call->verb == MOD_VERB_GAME) {
                is_in_level = false;
                continue;
            }
            is_in_level |= call->verb == MOD_VERB_LEVEL;
            if (is_in_level == (pass == 1) && !is_other_game) {
                sorted[count++] = *call;
            }
        }
    }
    for (int32_t i = 0; i < manifest->count; i++) {
        MOD_CALL *const call = &manifest->calls[i];
        if (call->verb == MOD_VERB_GAME || is_other_game) {
            M_FreeCall(call);
        }
    }
    Memory_Free(manifest->calls);
    manifest->calls = sorted;
    manifest->count = count;
}

// Splits one gate, without its leading "!", into the name of the option and
// the value or nullptr, as owned text.
static void M_SplitGate(
    const char *const gate, const size_t size, char **const name,
    char **const value)
{
    const char *const equals = memchr(gate, '=', size);
    const size_t name_size = equals != nullptr ? (size_t)(equals - gate) : size;
    *name = Memory_Alloc(name_size + 1);
    memcpy(*name, gate, name_size);
    *value = nullptr;
    if (equals != nullptr) {
        const size_t value_size = size - name_size - 1;
        *value = Memory_Alloc(value_size + 1);
        memcpy(*value, equals + 1, value_size);
    }
}

RESULT Mod_Manifest_ParseWithIncludes(
    const char *const text, const char *const file_name, MOD_READ_FN read,
    void *const user, const int32_t game, MOD_MANIFEST *const out)
{
    *out = (MOD_MANIFEST) {};
    M_SCOPE scope = { .game = game, .is_active = true };
    RESULT result = M_ParseText(text, file_name, read, user, 0, &scope, out);
    if (IS_OK(result) && game != 0) {
        M_KeepGame(out, scope.has_game && !scope.has_match);
    }
    if (IS_OK(result)) {
        result = M_CheckLevels(out);
    }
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
        text, file_name, nullptr, nullptr, 0, out);
}

void Mod_Manifest_Free(MOD_MANIFEST *const manifest)
{
    for (int32_t i = 0; i < manifest->count; i++) {
        M_FreeCall(&manifest->calls[i]);
    }
    Memory_FreePointer(&manifest->calls);
    manifest->count = 0;
    for (int32_t i = 0; i < manifest->file_count; i++) {
        Memory_Free(manifest->files[i]);
    }
    Memory_FreePointer(&manifest->files);
    manifest->file_count = 0;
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

char *Mod_Call_GetGate(const MOD_CALL *const call)
{
    if (call->verb != MOD_VERB_WHEN && call->verb != MOD_VERB_UNLESS) {
        return nullptr;
    }
    const MOD_ARG *const value = Mod_Call_Get(call, "value");
    return String_Format(
        "%s%s%s%s", call->verb == MOD_VERB_UNLESS ? "!" : "",
        Mod_Call_Get(call, "option")->text, value != nullptr ? "=" : "",
        value != nullptr ? value->text : "");
}

char *Mod_Manifest_GetGates(const MOD_MANIFEST *const manifest)
{
    char *gates = nullptr;
    for (int32_t i = 0; i < manifest->count; i++) {
        char *const gate = Mod_Call_GetGate(&manifest->calls[i]);
        if (gate == nullptr) {
            continue;
        }
        char *const joined = gates == nullptr
            ? Memory_DupStr(gate)
            : String_Format("%s\n%s", gates, gate);
        Memory_Free(gate);
        Memory_Free(gates);
        gates = joined;
    }
    return gates;
}

char *Mod_Call_GetGates(const MOD_CALL *const call, const char *const base)
{
    size_t size = base != nullptr ? strlen(base) + 1 : 0;
    for (int32_t i = 0; i < call->gate_count; i++) {
        size += strlen(call->gates[i]) + 1;
    }
    if (size == 0) {
        return nullptr;
    }
    char *const gates = Memory_Alloc(size);
    if (base != nullptr) {
        strcpy(gates, base);
    }
    for (int32_t i = 0; i < call->gate_count; i++) {
        if (gates[0] != '\0') {
            strcat(gates, "\n");
        }
        strcat(gates, call->gates[i]);
    }
    return gates;
}

bool Mod_Gates_AllHold(
    const char *const gates, bool (*const holds)(const char *, const char *))
{
    const char *at = gates;
    while (at != nullptr && *at != '\0') {
        const char *end = strchr(at, '\n');
        if (end == nullptr) {
            end = at + strlen(at);
        }
        const bool negated = *at == '!';
        const char *const start = negated ? at + 1 : at;
        char *name;
        char *value;
        M_SplitGate(start, (size_t)(end - start), &name, &value);
        const bool holds_now = holds(name, value) != negated;
        Memory_Free(name);
        Memory_Free(value);
        if (!holds_now) {
            return false;
        }
        at = *end == '\n' ? end + 1 : end;
    }
    return true;
}

const MOD_CALL *Mod_Manifest_FindBadGate(
    const MOD_MANIFEST *const manifest,
    char *(*const check)(const char *, const char *), char **const problem)
{
    for (int32_t i = 0; i < manifest->count; i++) {
        const MOD_CALL *const call = &manifest->calls[i];
        if (call->verb == MOD_VERB_WHEN || call->verb == MOD_VERB_UNLESS) {
            const MOD_ARG *const value = Mod_Call_Get(call, "value");
            *problem = check(
                Mod_Call_Get(call, "option")->text,
                value != nullptr ? value->text : nullptr);
            if (*problem != nullptr) {
                return call;
            }
        }
        for (int32_t j = 0; j < call->gate_count; j++) {
            const char *const gate = call->gates[j];
            const char *const start = gate[0] == '!' ? gate + 1 : gate;
            char *name;
            char *value;
            M_SplitGate(start, strlen(start), &name, &value);
            *problem = check(name, value);
            Memory_Free(name);
            Memory_Free(value);
            if (*problem != nullptr) {
                return call;
            }
        }
    }
    return nullptr;
}

const MOD_CALL *Mod_Manifest_FindDisabled(
    const MOD_MANIFEST *const manifest, const int32_t from, const int32_t to)
{
    for (int32_t i = from; i < to; i++) {
        if (manifest->calls[i].verb == MOD_VERB_DISABLED) {
            return &manifest->calls[i];
        }
    }
    return nullptr;
}

int32_t Mod_Manifest_GetFirstLevel(const MOD_MANIFEST *const manifest)
{
    int32_t i = 0;
    while (i < manifest->count && manifest->calls[i].verb != MOD_VERB_LEVEL) {
        i++;
    }
    return i;
}

int32_t Mod_Manifest_GetSectionEnd(
    const MOD_MANIFEST *const manifest, int32_t i)
{
    while (i < manifest->count && manifest->calls[i].verb == MOD_VERB_LEVEL) {
        i++;
    }
    while (i < manifest->count && manifest->calls[i].verb != MOD_VERB_LEVEL) {
        i++;
    }
    return i;
}

MOD_SECTION_MATCH Mod_Manifest_MatchLevel(
    const MOD_MANIFEST *const manifest, const char *const file_name,
    const uint64_t hash, const MOD_CALL **const cause)
{
    const MOD_CALL *disabled = nullptr;
    const MOD_CALL *skipped = nullptr;
    int32_t i = 0;
    while (file_name != nullptr && i < manifest->count) {
        if (manifest->calls[i].verb != MOD_VERB_LEVEL) {
            i++;
            continue;
        }
        const int32_t end = Mod_Manifest_GetSectionEnd(manifest, i);
        const MOD_CALL *const section_disabled =
            Mod_Manifest_FindDisabled(manifest, i, end);
        for (; i < end && manifest->calls[i].verb == MOD_VERB_LEVEL; i++) {
            const MOD_CALL *const call = &manifest->calls[i];
            if (!String_Equivalent(
                    Mod_Call_Get(call, "file")->text, file_name)) {
                continue;
            }
            const MOD_ARG *const expected = Mod_Call_Get(call, "hash");
            if (section_disabled != nullptr) {
                disabled = disabled != nullptr ? disabled : section_disabled;
            } else if (
                expected == nullptr || (uint64_t)expected->number == hash) {
                *cause = nullptr;
                return MOD_SECTION_APPLIES;
            } else {
                skipped = skipped != nullptr ? skipped : call;
            }
        }
        i = end;
    }
    *cause = disabled != nullptr ? disabled : skipped;
    return disabled != nullptr ? MOD_SECTION_DISABLED
        : skipped != nullptr   ? MOD_SECTION_SKIPPED
                               : MOD_SECTION_NONE;
}
