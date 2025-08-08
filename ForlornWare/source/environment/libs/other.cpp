#include "other.hpp"

namespace tools
{
	class bytecode_encoder : public Luau::BytecodeEncoder {
		inline void encode(uint32_t* data, size_t count) override {

			for (auto i = 0u; i < count;) {

				auto& opcode = *reinterpret_cast<uint8_t*>(data + i);

				i += Luau::getOpLength(LuauOpcode(opcode));

				opcode *= 227;
			}
		}
	};

	std::string compress_bytecode(const std::string& bytecode) {
		const auto data_size = bytecode.size();
		const auto max_size = ZSTD_compressBound(data_size);
		auto buffer = std::vector<char>(max_size + 8);

		strcpy_s(&buffer[0], buffer.capacity(), ("RSB1"));
		memcpy_s(&buffer[4], buffer.capacity(), &data_size, sizeof(data_size));

		const auto compressed_size = ZSTD_compress(&buffer[8], max_size, bytecode.data(), data_size, ZSTD_maxCLevel());
		if (ZSTD_isError(compressed_size))
			return "";

		const auto size = compressed_size + 8;
		const auto key = XXH32(buffer.data(), size, 42u);
		const auto bytes = reinterpret_cast<const uint8_t*>(&key);

		for (auto i = 0u; i < size; ++i)
			buffer[i] ^= bytes[i % 4] + i * 41u;

		return std::string(buffer.data(), size);
	}
}

int identify_executor(lua_State* l)
{
	lua_pushstring(l, "ForlornWare");
	lua_pushstring(l, "0.0.1");
	return 2;
}

int getgenv(lua_State* L) {
	lua_pushvalue(L, LUA_ENVIRONINDEX);
	return 1;
}

int loadstring(lua_State* L)
{
	const char* src = luaL_checklstring(L, 1, nullptr);
	const char* name = luaL_optlstring(L, 2, "@ForlornWare", nullptr);

	std::string source(src);
	std::string chunk_name(name);

	auto encoder = tools::bytecode_encoder();
	const auto bytecode = Luau::compile("script = Instance.new('LocalScript');" + source, { 1, 1, 0 }, {}, &encoder);
	std::string compressed = tools::compress_bytecode(bytecode);

	if (roblox::luavm_load((int64_t)L, &compressed, chunk_name.c_str(), 0) != LUA_OK) {
		lua_pushnil(L);
		lua_pushvalue(L, -1);
		return 2;
	}

	auto* closure = const_cast<Closure*>(static_cast<const Closure*>(lua_topointer(L, -1)));
	task_scheduler::set_proto_capabilities(closure->l.p, &max_caps);

	return 1;
}

namespace other
{
	static const luaL_Reg funcs[] = {
		{"identifyexecutor", identify_executor},
		{"getgenv", getgenv},

		{"loadstring", loadstring},
		{nullptr, nullptr}
	};
}