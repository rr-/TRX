// Runs the pause screen of the flat menu system. The assertions live in
// mods/flat/pause.lua.

#include <harness/screen_module.h>

int main(void)
{
    static const char *const deps[] = { "objects", "stats", "strings",
                                        "weapons", nullptr };
    return ScreenModule_RunWith("mods/flat/pause", deps);
}
