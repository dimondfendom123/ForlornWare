#pragma once
#include "Windows.h"
#include "iostream"
#include "vector"
#include "VM/src/lobject.h"
#include "VM/src/lstate.h"
#include "VM/src/lapi.h"
#include "update.hpp"
#include "globals.hpp"

#include "task_scheduler.hpp"

#include "VM/include/lua.h"
#include "VM/include/lualib.h"
#include "VM/src/lcommon.h"
#include "VM/src/lstring.h"
#include "VM/src/lfunc.h"
#include "VM/src/lmem.h"
#include "VM/src/lgc.h"

#include "zstd/include/zstd/zstd.h"
#include "zstd/include/zstd/xxhash.h"

#include "Compiler/include/Luau/Compiler.h"
#include "Compiler/include/luacode.h"
#include "Common/include/Luau/BytecodeUtils.h"
#include "Compiler/include/Luau/BytecodeBuilder.h"

class environment
{
public:
	static void initialize(lua_State* l);
};