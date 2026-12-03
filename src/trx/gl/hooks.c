#include <trx/gl/hooks.h>

#include <trx/core/memory.h>
#include <trx/core/strings.h>

#include <string.h>

#define M_HOOK_LINE "#pragma hook"

static const TRX_GL_HOOK m_Hooks[] = {
    { .name = "post_color", .include = "hooks/post_color.glsl" },
};

static const char *M_FindHookLine(const char *const text, size_t *const len)
{
    const char *line = text;
    while (line != nullptr && *line != '\0') {
        if (strncmp(line, M_HOOK_LINE, strlen(M_HOOK_LINE)) == 0) {
            const char *const end = line + strlen(M_HOOK_LINE);
            if (*end == '\n') {
                *len = end + 1 - line;
                return line;
            }
            if (end[0] == '\r' && end[1] == '\n') {
                *len = end + 2 - line;
                return line;
            }
        }
        line = strchr(line, '\n');
        if (line != nullptr) {
            line++;
        }
    }
    return nullptr;
}

static int32_t M_CountLines(const char *const text, const char *const end)
{
    int32_t count = 0;
    for (const char *c = text; c < end; c++) {
        if (*c == '\n') {
            count++;
        }
    }
    return count;
}

const TRX_GL_HOOK *TRX_GL_Hooks_Get(const int32_t index)
{
    if (index < 0 || (size_t)index >= sizeof(m_Hooks) / sizeof(m_Hooks[0])) {
        return nullptr;
    }
    return &m_Hooks[index];
}

const TRX_GL_HOOK *TRX_GL_Hooks_Find(const char *const name)
{
    for (size_t i = 0; i < sizeof(m_Hooks) / sizeof(m_Hooks[0]); i++) {
        if (strcmp(m_Hooks[i].name, name) == 0) {
            return &m_Hooks[i];
        }
    }
    return nullptr;
}

const TRX_GL_HOOK *TRX_GL_Hooks_FindByInclude(const char *const include)
{
    for (size_t i = 0; i < sizeof(m_Hooks) / sizeof(m_Hooks[0]); i++) {
        if (strcmp(m_Hooks[i].include, include) == 0) {
            return &m_Hooks[i];
        }
    }
    return nullptr;
}

char *TRX_GL_Hooks_Compose(
    const char *const text, const char *const *const snippets,
    const int32_t count)
{
    size_t len = 0;
    const char *const line = M_FindHookLine(text, &len);
    if (line == nullptr) {
        return nullptr;
    }
    char *result = String_Format("%.*s", (int)(line - text), text);
    for (int32_t i = 0; i < count; i++) {
        char *const next =
            String_Format("%s{\n#line 1\n%s\n}\n", result, snippets[i]);
        Memory_Free(result);
        result = next;
    }
    char *const done = count == 0
        ? String_Format("%s\n%s", result, line + len)
        : String_Format(
              "%s#line %d\n%s", result, M_CountLines(text, line) + 2,
              line + len);
    Memory_Free(result);
    return done;
}
