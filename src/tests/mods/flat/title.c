// Runs the title menu of the flat menu system. The assertions live in
// mods/flat/title.lua.

#include <harness/screen_module.h>

int main(void)
{
    static const char *const deps[] = { "objects", "stats", "strings",
                                        "weapons", nullptr };
    return ScreenModule_RunWith("mods/flat/title", deps);
}
