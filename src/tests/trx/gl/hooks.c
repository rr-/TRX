#include <harness/harness.h>

#include <trx/core/memory.h>
#include <trx/gl/hooks.h>

#define M_HOOK_TEXT                                                            \
    "vec3 postColor(vec3 color, vec2 texel)\n"                                 \
    "{\n"                                                                      \
    "#pragma hook\n"                                                           \
    "    return color;\n"                                                      \
    "}\n"

TEST(finds_a_hook_by_name_and_by_include)
{
    const TRX_GL_HOOK *const hook = TRX_GL_Hooks_Find("post_color");
    CHECK_NOT_NULL(hook);
    CHECK(TRX_GL_Hooks_FindByInclude("hooks/post_color.glsl") == hook);
    CHECK(TRX_GL_Hooks_Get(0) == hook);
    CHECK(TRX_GL_Hooks_Find("pre_color") == nullptr);
}

TEST(composes_no_snippets_as_the_default)
{
    char *const text = TRX_GL_Hooks_Compose(M_HOOK_TEXT, nullptr, 0);
    CHECK_EQ_STR(
        text,
        "vec3 postColor(vec3 color, vec2 texel)\n"
        "{\n"
        "\n"
        "    return color;\n"
        "}\n");
    Memory_Free(text);
}

TEST(composes_the_snippets_in_their_order)
{
    const char *const snippets[] = { "color *= 0.5;", "color.r = 1.0;" };
    char *const text = TRX_GL_Hooks_Compose(M_HOOK_TEXT, snippets, 2);
    CHECK_EQ_STR(
        text,
        "vec3 postColor(vec3 color, vec2 texel)\n"
        "{\n"
        "{\n#line 1\ncolor *= 0.5;\n}\n"
        "{\n#line 1\ncolor.r = 1.0;\n}\n"
        "#line 4\n"
        "    return color;\n"
        "}\n");
    Memory_Free(text);
}

TEST(composes_nothing_without_a_hook_line)
{
    const char *const snippets[] = { "color *= 0.5;" };
    CHECK(TRX_GL_Hooks_Compose("void main() {}\n", snippets, 1) == nullptr);
}

TEST(composes_a_hook_line_with_crlf)
{
    const char *const snippets[] = { "color *= 0.5;" };
    char *const text = TRX_GL_Hooks_Compose(
        "void main()\r\n{\r\n#pragma hook\r\n}\r\n", snippets, 1);
    CHECK_EQ_STR(
        text,
        "void main()\r\n{\r\n"
        "{\n#line 1\ncolor *= 0.5;\n}\n"
        "#line 4\n"
        "}\r\n");
    Memory_Free(text);
}

TEST(composes_nothing_for_a_hook_line_with_more_text)
{
    const char *const snippets[] = { "color *= 0.5;" };
    CHECK(
        TRX_GL_Hooks_Compose("void main() {\n#pragma hooks\n}\n", snippets, 1)
        == nullptr);
}
