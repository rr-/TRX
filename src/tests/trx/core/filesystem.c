#include <harness/harness.h>

#include <trx/core/filesystem.h>
#include <trx/core/memory.h>

static void M_CheckStem(const char *const path, const char *const expected)
{
    char *stem = FS_GetStem(path);
    CHECK_EQ_STR(stem, expected);
    Memory_FreePointer(&stem);
}

TEST(a_base_name_is_what_follows_the_last_separator)
{
    CHECK_EQ_STR(FS_GetBaseName("wall.tr2"), "wall.tr2");
    CHECK_EQ_STR(FS_GetBaseName("data/wall.tr2"), "wall.tr2");
    CHECK_EQ_STR(FS_GetBaseName("data\\wall.tr2"), "wall.tr2");
    CHECK_EQ_STR(FS_GetBaseName("data\\levels/wall.tr2"), "wall.tr2");
    CHECK_NULL(FS_GetBaseName(nullptr));
}

TEST(a_stem_is_the_file_name_without_its_extension)
{
    M_CheckStem("wall.tr2", "wall");
    M_CheckStem("wall", "wall");
}

TEST(a_stem_keeps_neither_directory_nor_separator_flavour)
{
    M_CheckStem("data/wall.tr2", "wall");
    M_CheckStem("data\\wall.tr2", "wall");
    M_CheckStem("data\\levels/wall.tr2", "wall");
}

// A name is cut at the last dot, so a version or a date in it stays part of
// the stem rather than ending it.
TEST(a_stem_ends_at_the_last_dot)
{
    M_CheckStem("wall.v2.tr2", "wall.v2");
    M_CheckStem(".hidden", "");
}

TEST(a_path_that_is_not_there_has_no_stem)
{
    CHECK_NULL(FS_GetStem(nullptr));
}

TEST(a_sub_path_stays_inside_its_directory)
{
    CHECK(FS_IsSubPath("init.lua"));
    CHECK(FS_IsSubPath("shaders/tint.glsl"));
    CHECK(FS_IsSubPath("a..b/c..lua"));
    CHECK(!FS_IsSubPath(nullptr));
    CHECK(!FS_IsSubPath(""));
    CHECK(!FS_IsSubPath("../init.lua"));
    CHECK(!FS_IsSubPath("a/../../init.lua"));
    CHECK(!FS_IsSubPath("a\\..\\init.lua"));
    CHECK(!FS_IsSubPath("a/.."));
    CHECK(!FS_IsSubPath("/etc/init.lua"));
    CHECK(!FS_IsSubPath("\\init.lua"));
    CHECK(!FS_IsSubPath("C:init.lua"));
}
