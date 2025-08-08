#include "scheduler.hpp"
#include "filesystem"

#include "environment/env.hpp"

int hook_scheduler(lua_State* L)
{
    if (!globals::execution_queue.empty())
    {
        auto script = std::move(globals::execution_queue.front());
        globals::execution_queue.pop();

        execution::execute_script(globals::forlorn_state, std::move(script));
    }
    return 0;
}

void scheduler::initialize_scheduler()
{
    globals::roblox_state = (lua_State*)(task_scheduler::get_lua_state(0, 0));

    globals::forlorn_state = lua_newthread(globals::roblox_state);

    task_scheduler::set_thread_capabilities(globals::forlorn_state, 8, max_caps);

    luaL_sandboxthread(globals::forlorn_state);

    environment::initialize(globals::forlorn_state);

    lua_getglobal(globals::forlorn_state, "game");
    lua_getfield(globals::forlorn_state, -1, "GetService");
    lua_pushvalue(globals::forlorn_state, -2);

    lua_pushstring(globals::forlorn_state, "RunService");
    lua_pcall(globals::forlorn_state, 2, 1, 0);

    lua_getfield(globals::forlorn_state, -1, "Stepped");
    lua_getfield(globals::forlorn_state, -1, "Connect");
    lua_pushvalue(globals::forlorn_state, -2);

    lua_pushcclosure(globals::forlorn_state, hook_scheduler, nullptr, 0);
    lua_pcall(globals::forlorn_state, 2, 0, 0);
    lua_pop(globals::forlorn_state, 2);
}

void scheduler::send_script(const std::string& script)
{
    globals::execution_queue.push(script);
}