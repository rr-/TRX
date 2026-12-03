// Runs the shipped flat menu. The assertions live in mods/flat/screen.lua.

#include <harness/screen_module.h>

int main(void)
{
    static const char *const deps[] = { "items",   "lara",    "objects",
                                        "strings", "weapons", nullptr };
    return ScreenModule_RunWith("mods/flat/screen", deps);
}
