#include "features/ElytraSwap.h"

namespace bedrock_tweak::features {

void ElytraSwap::init(ll::mod::NativeMod& mod, ModConfig& cfg) {
    sConfig      = &cfg;
    sGroundTicks = 0;
    sBackup      = std::nullopt;
    mod.getLogger().info("[ElytraSwap] Ready (verification build, awaiting vtable slot binding).");
}

void ElytraSwap::shutdown() {
    onExitWorld();
}

void ElytraSwap::onExitWorld() {
    sGroundTicks = 0;
    sBackup      = std::nullopt;
}

void ElytraSwap::onTick(bool holdingFirework, bool onGroundOrSafe, bool isGliding) {
    if (!sConfig || !sConfig->elytraSwapEnabled) return;

    if (holdingFirework) {
        sGroundTicks = 0;
        if (!sBackup.has_value()) {
            // Phase 2: 绑定背包与胸甲槽交互后在此触发互换
        }
        return;
    }

    if (!sBackup.has_value()) return;

    if (onGroundOrSafe && !isGliding) {
        ++sGroundTicks;
        if (sGroundTicks >= sConfig->elytraLandDelayTicks) {
            sBackup.reset();
            sGroundTicks = 0;
        }
    } else {
        sGroundTicks = 0;
    }
}

} // namespace bedrock_tweak::features
