#pragma once
#include "mod/Config.h"
#include <optional>
#include <pl/Mod.hpp>
#include <string>

namespace bedrock_tweak::features {

struct SwapBackup {
    int         originalSlot = -1;
    std::string chestplateId;
};

class ElytraSwap {
public:
    static void init(ll::mod::NativeMod& mod, ModConfig& cfg);
    static void shutdown();

    static void onTick(bool holdingFirework, bool onGroundOrSafe, bool isGliding);
    static void onExitWorld();

private:
    static inline ModConfig*                sConfig      = nullptr;
    static inline int                       sGroundTicks = 0;
    static inline std::optional<SwapBackup> sBackup      = std::nullopt;
};

} // namespace bedrock_tweak::features
