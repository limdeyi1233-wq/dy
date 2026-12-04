#include "features/Freecam.h"

namespace bedrock_tweak::features {

void Freecam::init(ll::mod::NativeMod& mod, ModConfig& cfg) {
    sConfig = &cfg;
    sActive = cfg.freecamEnabled;
    mod.getLogger().info("[Freecam] Ready (verification build, awaiting vtable slot binding).");
}

void Freecam::shutdown() {
    sActive = false;
    sOffset = {0.0f, 0.0f, 0.0f};
}

void Freecam::toggle() {
    sActive = !sActive;
    if (!sActive) {
        sOffset = {0.0f, 0.0f, 0.0f};
    }
    if (sConfig) {
        sConfig->freecamEnabled = sActive;
    }
}

bool Freecam::isActive() {
    return sActive;
}

void Freecam::updatePosition(float forward, float strafe, float vertical, float deltaSeconds) {
    if (!sActive || !sConfig) return;
    const float speed = sConfig->freecamSpeed * 12.0f * deltaSeconds;
    sOffset[0] += strafe * speed;
    sOffset[1] += vertical * speed;
    sOffset[2] += forward * speed;
}

std::array<float, 3> Freecam::getCameraOffset() {
    return sOffset;
}

} // namespace bedrock_tweak::features
