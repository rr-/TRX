// Runs the menu that the setting picks. The assertions live in
// modules/ui/menu.lua.

#include <harness/screen_module.h>

int main(void)
{
    static const char *const deps[] = { "objects", "strings", "weapons",
                                        nullptr };
    return ScreenModule_RunWith("modules/ui/menu", deps);
}
