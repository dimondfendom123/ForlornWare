#pragma once
#include <cstdint>
#include <lua.h>
#include <Windows.h>
#include <queue>
#include <string>

inline uintptr_t max_caps = 0xEFFFFFFFFFFFFFFF;

namespace globals {
    inline lua_State* roblox_state;
    inline lua_State* forlorn_state;

    inline std::queue<std::string> execution_queue = {};

    inline bool execution = false;
}