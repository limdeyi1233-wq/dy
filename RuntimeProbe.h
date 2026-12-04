#pragma once
#include <cstdint>
#include <pl/Mod.hpp>

namespace bedrock_tweak {

class RuntimeProbe {
public:
    static std::uintptr_t findMinecraftBase();
    static void           verifyVtables(ll::mod::NativeMod& mod);
};

} // namespace bedrock_tweak
