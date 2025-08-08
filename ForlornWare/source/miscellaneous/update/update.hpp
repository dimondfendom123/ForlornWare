#pragma once
#include <cstdint>
#include <string>
#include <Windows.h>
#include <iostream>

#include "encryptions/encryptions.hpp"
#include "shuffles.hpp"

typedef struct lua_State;

#define xreb(x) (x + (uintptr_t)(GetModuleHandle(nullptr)))

namespace update
{
	namespace roblox
	{
		const uintptr_t print = xreb(0x16C1A30);
		const uintptr_t task_scheduler = xreb(0x69CD068);
		const uintptr_t luavm_load = xreb(0xCC0A60);
		const uintptr_t luad_throw = xreb(0x27C35E0);
	}

	namespace lua
	{
		const uintptr_t luao_nilobject = xreb(0x47AAE88);
		const uintptr_t luau_execute = xreb(0x27F5E40);
		const uintptr_t luah_dummynode = xreb(0x47AA5B8);
	}

	namespace luastate
	{
		const uintptr_t get_global_state = xreb(0xF2A5F0);
		const uintptr_t decrypt_lua_state = xreb(0xCBDE70);
	}

	namespace offsets
	{
		namespace job
		{
			const uintptr_t job_start = 0x1D8;
			const uintptr_t job_name = 0x18;
		}

		namespace scriptcontext 
		{
			const uintptr_t script_context_job = 0x1F8;
		}

		namespace luastate
		{
			const uintptr_t global_state = 0x140;
			const uintptr_t decrypt_state = 0x88;
		}
	}
}

namespace roblox
{
	using print_func_t = int(__fastcall*)(int, const char*, ...);
	inline print_func_t r_print = reinterpret_cast<print_func_t>(update::roblox::print);

	using get_global_state_t = uintptr_t(__fastcall*)(uintptr_t, uintptr_t*, uintptr_t*);
	inline get_global_state_t get_global_state = reinterpret_cast<get_global_state_t>(update::luastate::get_global_state);

	using decrypt_lua_state_t = uintptr_t(__fastcall*)(uintptr_t);
	inline decrypt_lua_state_t decrypt_lua_state = reinterpret_cast<decrypt_lua_state_t>(update::luastate::decrypt_lua_state);

	using luavm_load_t = uintptr_t(__fastcall*)(int64_t, std::string*, const char*, int);
	inline luavm_load_t luavm_load = reinterpret_cast<luavm_load_t>(update::roblox::luavm_load);

	using luad_throw_t = void(__fastcall*)(lua_State*, int);
	inline luad_throw_t luad_throw = reinterpret_cast<luad_throw_t>(update::roblox::luad_throw);
}