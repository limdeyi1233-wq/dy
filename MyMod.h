#pragma once
#include "mod/Config.h"
#include <pl/Mod.hpp>

namespace bedrock_tweak {

class MyMod {
public:
    MyMod();

    bool load();
    bool enable();
    bool disable();
    bool unload();

    ll::mod::NativeMod& getSelf() const { return mSelf; }
    ModConfig&          getConfig() { return mConfig; }

private:
    ll::mod::NativeMod& mSelf;
    ModConfig           mConfig;
};

} // namespace bedrock_tweak
