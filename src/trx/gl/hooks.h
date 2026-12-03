#pragma once

#include <stdint.h>

// A point in a shipped shader where mods add GLSL. The include file of the
// hook holds the default code and a line "#pragma hook", where the snippets
// of the mods go in their order.
typedef struct {
    const char *name;
    // The file as the #include line of the shipped shader names it.
    const char *include;
} TRX_GL_HOOK;

// Returns the hook at this index, or nullptr past the last hook.
const TRX_GL_HOOK *TRX_GL_Hooks_Get(int32_t index);

// Returns the hook with this name, or nullptr when there is none.
const TRX_GL_HOOK *TRX_GL_Hooks_Find(const char *name);

// Returns the hook that this included file holds, or nullptr when there is
// none.
const TRX_GL_HOOK *TRX_GL_Hooks_FindByInclude(const char *include);

// Returns the text of a hook file with the snippets in place of its hook
// line. Each snippet goes in a block of its own, and its line numbers start
// at 1, so that a compile error names the line of the snippet file. The lines
// after the snippets keep their line numbers in the hook file. Returns
// nullptr when the text has no hook line. The result is freed with
// Memory_Free.
char *TRX_GL_Hooks_Compose(
    const char *text, const char *const *snippets, int32_t count);
