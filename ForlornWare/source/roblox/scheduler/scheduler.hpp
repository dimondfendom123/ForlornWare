#pragma once
#include "Windows.h"
#include "iostream"
#include "vector"
#include "VM/src/lobject.h"
#include "VM/src/lstate.h"
#include "VM/src/lapi.h"
#include "update.hpp"
#include "globals.hpp"
#include "../execution/execution.hpp"
#include "../task_scheduler/task_scheduler.hpp"
#include "thread"

class scheduler
{
public:
	static void send_script(const std::string& script);
	static void initialize_scheduler();
};