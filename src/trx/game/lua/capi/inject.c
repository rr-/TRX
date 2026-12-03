#include <trx/game/inject2/mods.h>
#include <trx/game/lua/registry.h>
#include <trx/game/lua/utils/module.h>

#include <lauxlib.h>

// trxc.inject.list(): table[]
static int M_L_List(lua_State *const L)
{
    int32_t count = 0;
    const INJECT2_MOD_STATUS *const statuses = Inject2_Mods_GetStatuses(&count);
    lua_createtable(L, count, 0);
    for (int32_t i = 0; i < count; i++) {
        lua_createtable(L, 0, 3);
        lua_pushstring(L, statuses[i].id);
        lua_setfield(L, -2, "id");
        lua_pushinteger(L, statuses[i].state);
        lua_setfield(L, -2, "state");
        if (statuses[i].reason != nullptr) {
            lua_pushstring(L, statuses[i].reason);
            lua_setfield(L, -2, "reason");
        }
        lua_rawseti(L, -2, i + 1);
    }
    return 1;
}

static const luaL_Reg m_Module[] = {
    { "list", M_L_List },
    { nullptr, nullptr },
};

static void M_Create(lua_State *const L)
{
    LUA_RegisterModule(L, "inject", m_Module);
}

REGISTER_LUA_CAPI(.create = M_Create)
