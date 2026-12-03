#include <trx/game/output/shader_hooks.h>

#include <trx/core/filesystem.h>
#include <trx/core/log.h>
#include <trx/core/memory.h>
#include <trx/core/strings.h>
#include <trx/core/vector.h>
#include <trx/game/inject2/mods.h>
#include <trx/gl/hooks.h>
#include <trx/gl/program.h>
#include <trx/gl/renderer.h>

#include <string.h>

typedef struct {
    const TRX_GL_HOOK *hook;
    char *id;
    char *path;
    char *text;
} M_SNIPPET;

typedef struct {
    char *path;
    char *text;
} M_TEXT;

static VECTOR *m_Snippets = nullptr; // M_SNIPPET
static VECTOR *m_Texts = nullptr; // M_TEXT
static char *m_Key = nullptr;

static void M_FreeSnippet(M_SNIPPET *const snippet)
{
    Memory_FreePointer(&snippet->id);
    Memory_FreePointer(&snippet->path);
    Memory_FreePointer(&snippet->text);
}

static void M_Clear(VECTOR *const snippets)
{
    for (int32_t i = 0; i < snippets->count; i++) {
        M_FreeSnippet(Vector_Get(snippets, i));
    }
    Vector_Clear(snippets);
}

static char *M_FilterInclude(const char *const name, const char *const text)
{
    const TRX_GL_HOOK *const hook = TRX_GL_Hooks_FindByInclude(name);
    if (hook == nullptr || m_Snippets == nullptr) {
        return nullptr;
    }
    const char **const texts =
        Memory_Alloc(sizeof(char *) * (m_Snippets->count + 1));
    int32_t count = 0;
    for (int32_t i = 0; i < m_Snippets->count; i++) {
        const M_SNIPPET *const snippet = Vector_Get(m_Snippets, i);
        if (snippet->hook == hook) {
            texts[count++] = snippet->text;
        }
    }
    char *const result = TRX_GL_Hooks_Compose(text, texts, count);
    Memory_Free(texts);
    if (result == nullptr) {
        LOG_ERROR("%s has no hook line, so its snippets are left out", name);
    }
    return result;
}

static char *M_GetKey(const VECTOR *const snippets)
{
    char *key = Memory_DupStr("");
    for (int32_t i = 0; i < snippets->count; i++) {
        const M_SNIPPET *const snippet = Vector_Get(snippets, i);
        char *const next =
            String_Format("%s%s:%s\n", key, snippet->hook->name, snippet->path);
        Memory_Free(key);
        key = next;
    }
    return key;
}

// Returns the first line of the compile log in the message of a failed build,
// or the whole message when it has no log.
static char *M_GetFirstLogLine(const char *const message)
{
    const char *const start = strchr(message, '\n');
    if (start == nullptr) {
        return Memory_DupStr(message);
    }
    const char *const end = strchr(start + 1, '\n');
    return end != nullptr
        ? String_Format("%.*s", (int)(end - start - 1), start + 1)
        : Memory_DupStr(start + 1);
}

// Returns the text of a snippet file with its #include lines expanded from the
// folder of the mod. Reads each file once and keeps the text.
static RESULT M_GetText(
    const INJECT2_MOD_SHADER *const shader, char **const text)
{
    for (int32_t i = 0; i < m_Texts->count; i++) {
        const M_TEXT *const cached = Vector_Get(m_Texts, i);
        if (strcmp(cached->path, shader->path) == 0) {
            *text = Memory_DupStr(cached->text);
            return OK;
        }
    }
    char *content = nullptr;
    char *expanded = nullptr;
    RESULT result = FS_Load(shader->path, &content, nullptr);
    if (IS_OK(result)) {
        result = TRX_GL_Program_ExpandIncludes(content, shader->dir, &expanded);
    }
    Memory_Free(content);
    MUST(result);
    Vector_Add(
        m_Texts,
        &(M_TEXT) { .path = Memory_DupStr(shader->path), .text = expanded });
    *text = Memory_DupStr(expanded);
    return OK;
}

// Reads the snippets of all mods. A snippet that cannot be read drops its
// shader call.
static VECTOR *M_ReadSnippets(void)
{
    VECTOR *const snippets = Vector_Create(sizeof(M_SNIPPET));
    for (int32_t h = 0; TRX_GL_Hooks_Get(h) != nullptr; h++) {
        const TRX_GL_HOOK *const hook = TRX_GL_Hooks_Get(h);
        int32_t count = 0;
        const INJECT2_MOD_SHADER *const shaders =
            Inject2_Mods_GetShaders(hook->name, &count);
        for (int32_t i = 0; i < count; i++) {
            char *text = nullptr;
            RESULT result = M_GetText(&shaders[i], &text);
            if (!IS_OK(result)) {
                Inject2_Mods_SetShaderFailure(
                    shaders[i].id, shaders[i].path, result.msg);
                IGNORE(result);
                continue;
            }
            Vector_Add(
                snippets,
                &(M_SNIPPET) {
                    .hook = hook,
                    .id = Memory_DupStr(shaders[i].id),
                    .path = Memory_DupStr(shaders[i].path),
                    .text = text,
                });
        }
    }
    return snippets;
}

// Builds the programs with the snippets added one at a time, so that each
// snippet that does not compile drops only its own shader call.
static void M_BuildOneByOne(VECTOR *const candidates)
{
    bool is_built = false;
    for (int32_t i = 0; i < candidates->count; i++) {
        M_SNIPPET *const snippet = Vector_Get(candidates, i);
        Vector_Add(m_Snippets, snippet);
        RESULT result = TRX_GL_Renderer_RebuildProgram();
        is_built = IS_OK(result);
        if (is_built) {
            continue;
        }
        char *const line = M_GetFirstLogLine(result.msg);
        char *const reason = String_Format(
            "%s: the shader did not compile: %s", snippet->path, line);
        Inject2_Mods_SetShaderFailure(snippet->id, snippet->path, reason);
        Memory_Free(reason);
        Memory_Free(line);
        IGNORE(result);
        Vector_RemoveAt(m_Snippets, m_Snippets->count - 1);
        M_FreeSnippet(snippet);
    }
    if (!is_built) {
        SHOULD(
            TRX_GL_Renderer_RebuildProgram(),
            "The shaders keep their previous snippets");
    }
    Vector_Clear(candidates);
}

void Output_ShaderHooks_Init(void)
{
    m_Snippets = Vector_Create(sizeof(M_SNIPPET));
    m_Texts = Vector_Create(sizeof(M_TEXT));
    m_Key = Memory_DupStr("");
    TRX_GL_Program_SetIncludeFilter(M_FilterInclude);
    Output_ShaderHooks_Apply();
}

void Output_ShaderHooks_Apply(void)
{
    if (m_Snippets == nullptr) {
        return;
    }

    VECTOR *const candidates = M_ReadSnippets();
    char *const key = M_GetKey(candidates);
    if (m_Key != nullptr && strcmp(m_Key, key) == 0) {
        Memory_Free(key);
        M_Clear(candidates);
        Vector_Free(candidates);
        return;
    }
    Memory_Free(m_Key);
    m_Key = key;

    M_Clear(m_Snippets);
    for (int32_t i = 0; i < candidates->count; i++) {
        Vector_Add(m_Snippets, Vector_Get(candidates, i));
    }
    RESULT result = TRX_GL_Renderer_RebuildProgram();
    if (IS_OK(result)) {
        Vector_Clear(candidates);
    } else {
        IGNORE(result);
        Vector_Clear(m_Snippets);
        M_BuildOneByOne(candidates);
        Memory_Free(m_Key);
        m_Key = M_GetKey(m_Snippets);
    }
    Vector_Free(candidates);
}

void Output_ShaderHooks_Shutdown(void)
{
    TRX_GL_Program_SetIncludeFilter(nullptr);
    if (m_Snippets != nullptr) {
        M_Clear(m_Snippets);
        Vector_Free(m_Snippets);
        m_Snippets = nullptr;
    }
    if (m_Texts != nullptr) {
        for (int32_t i = 0; i < m_Texts->count; i++) {
            M_TEXT *const text = Vector_Get(m_Texts, i);
            Memory_FreePointer(&text->path);
            Memory_FreePointer(&text->text);
        }
        Vector_Free(m_Texts);
        m_Texts = nullptr;
    }
    Memory_FreePointer(&m_Key);
}
