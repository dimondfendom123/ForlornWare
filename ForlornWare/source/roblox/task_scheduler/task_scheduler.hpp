#pragma once
#include "Windows.h"
#include "iostream"
#include "vector"
#include "VM/src/lobject.h"
#include "VM/src/lstate.h"
#include "VM/src/lapi.h"
#include "update.hpp"

class task_scheduler
{
public:
	static std::vector<uintptr_t> get_jobs_by_name(const std::string& name);
	static uintptr_t get_lua_state(uintptr_t identity, uintptr_t script);
	static uintptr_t get_datamodel();

	static void set_proto_capabilities(Proto* p, uintptr_t* c);
	static void set_thread_capabilities(lua_State* l, int lvl, uintptr_t c);
};