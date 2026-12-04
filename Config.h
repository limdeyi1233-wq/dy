#pragma once

namespace bedrock_tweak {

struct ModConfig {
    int version = 1;

    // 模组总开关
    bool modEnabled = true;

    // 灵魂出窍 (Freecam)
    bool  freecamEnabled      = false;
    float freecamSpeed        = 1.0f;
    bool  freecamHideHand     = true;
    bool  freecamHideHud      = false;
    bool  freecamLockMovement = true;

    // 空中换鞘翅 (ElytraSwap)
    bool elytraSwapEnabled    = true;
    int  elytraLandDelayTicks = 5;
    int  elytraMinDurability  = 2;
};

} // namespace bedrock_tweak
