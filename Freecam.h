#pragma once
#include "mod/Config.h"
#include <array>
#include <pl/Mod.hpp>

namespace bedrock_tweak::features {

class Freecam {
public:
    static void init(ll::mod::NativeMod& mod, ModConfig& cfg);
    static void shutdown();

    static void toggle();
    static bool isActive();
    static void updatePosition(float forward, float strafe, float vertical, float deltaSeconds);
    static std::array<float, 3> getCameraOffset();

private:
    static inline bool                 sActive = false;
    static inline ModConfig*           sConfig = nullptr;
    static inline std::array<float, 3> sOffset{0.0f, 0.0f, 0.0f};
};

} // namespace bedrock_tweak::features
