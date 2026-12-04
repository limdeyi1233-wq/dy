#include "mod/MyMod.h"
#include "features/ElytraSwap.h"
#include "features/Freecam.h"
#include "mod/RuntimeProbe.h"
#include <pl/Config.hpp>

namespace bedrock_tweak {

MyMod::MyMod() : mSelf(*ll::mod::NativeMod::current()) {}

bool MyMod::load() {
    auto& logger = getSelf().getLogger();
    logger.info("Loading BedrockTweakNative (1.21.130.3)...");

    pl::config::ConfigFile<ModConfig> cfgFile(getSelf().getConfigDir() / "config.json");
    cfgFile.load(mConfig);
    cfgFile.save(mConfig);
    return true;
}

bool MyMod::enable() {
    auto& logger = getSelf().getLogger();
    if (!mConfig.modEnabled) {
        logger.info("BedrockTweakNative is disabled in config.json.");
        return true;
    }

    RuntimeProbe::verifyVtables(mSelf);
    features::Freecam::init(mSelf, mConfig);
    features::ElytraSwap::init(mSelf, mConfig);
    return true;
}

bool MyMod::disable() {
    features::Freecam::shutdown();
    features::ElytraSwap::shutdown();
    return true;
}

bool MyMod::unload() {
    return true;
}

} // namespace bedrock_tweak
