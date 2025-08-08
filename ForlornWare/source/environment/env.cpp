#include "env.hpp"

#include "libs/other.hpp"

void register_env_functions(lua_State* l, const luaL_Reg* functions) {
	lua_pushvalue(l, LUA_GLOBALSINDEX);
	luaL_register(l, nullptr, functions);
	lua_pop(l, 1);
}

void register_env_members(lua_State* l, const luaL_Reg* functions, const std::string& global_name) {
	luaL_register(l, global_name.c_str(), functions);
}

void environment::initialize(lua_State* l)
{
	register_env_functions(l, other::funcs);
}