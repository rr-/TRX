// Runs the shipped inventory ring. The assertions live in
// mods/ring/screen.lua.

#include <harness/screen_module.h>

int main(void)
{
    static const char *const deps[] = { "objects", "strings", "weapons",
                                        nullptr };
    return ScreenModule_RunWith("mods/ring/screen", deps);
}
