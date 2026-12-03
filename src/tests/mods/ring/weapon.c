// Runs the shipped weapon dialog module. The assertions live in
// mods/ring/weapon.lua.

#include <harness/screen_module.h>

int main(void)
{
    static const char *const deps[] = { "objects", "strings", "weapons",
                                        nullptr };
    return ScreenModule_RunWith("mods/ring/weapon", deps);
}
