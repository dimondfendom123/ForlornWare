#include "task_scheduler.hpp"

void task_scheduler::set_proto_capabilities(Proto* proto, uintptr_t* c)
{
	if (!proto) return;

	proto->userdata = c;
	for (int i = 0; i < proto->sizep; ++i)
		set_proto_capabilities(proto->p[i], c);
}

void task_scheduler::set_thread_capabilities(lua_State* l, int lvl, uintptr_t c)
{
	auto extra_space = (uintptr_t)(l->userdata);
	*(uintptr_t*)(extra_space + 0x48) = c;
	*(uintptr_t*)(extra_space + 0x30) = lvl;
}

std::vector<uintptr_t> get_all_jobs() {
	std::vector<uintptr_t> jobs;

	auto jobs_start = *(uintptr_t**)(update::roblox::task_scheduler + update::offsets::job::job_start);
	auto jobs_end = *(uintptr_t**)(update::roblox::task_scheduler + update::offsets::job::job_start + sizeof(void*));

	for (auto job = jobs_start; job != jobs_end; job += 2)
		jobs.push_back(*job);

	return jobs;
}

std::vector<uintptr_t> task_scheduler::get_jobs_by_name(const std::string& name)
{
	std::vector<uintptr_t> matched;

	for (auto& job : get_all_jobs())
		if (auto jobname = (std::string*)(job + update::offsets::job::job_name); *jobname == name)
			matched.push_back(job);

	return matched;
}

// thanks to atlantis for the scriptcontext method
uintptr_t task_scheduler::get_lua_state(uintptr_t identity, uintptr_t script)
{
	uintptr_t excluded_job = 0;

	for (auto& job : get_jobs_by_name("WaitingHybridScriptsJob")) {
		auto ctx = *(uintptr_t*)(job + update::offsets::scriptcontext::script_context_job);

		uintptr_t state = roblox::get_global_state(ctx + update::offsets::luastate::global_state, &identity, &script);
		auto lua_state = roblox::decrypt_lua_state(state + update::offsets::luastate::decrypt_state);

		lua_pushvalue((lua_State*)(lua_state), LUA_REGISTRYINDEX);
		auto reg_table = hvalue(index2addr((lua_State*)(lua_state), -1));

		if (reg_table->sizearray == 4) {
			excluded_job = job;
		}
	}

	for (auto& job : get_jobs_by_name("WaitingHybridScriptsJob")) {
		if (job != excluded_job) {
			const auto encrypted_state = roblox::get_global_state(*(uintptr_t*)(job + update::offsets::scriptcontext::script_context_job) + update::offsets::luastate::global_state, &identity, &script);
			return roblox::decrypt_lua_state(encrypted_state + update::offsets::luastate::decrypt_state);
		}
	}

	return 0;
}