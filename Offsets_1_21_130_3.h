#pragma once
#include <cstdint>

namespace bedrock_tweak::offsets {

// 从用户提供的 MCPE 1.21.130.3 (arm64-v8a) libminecraftpe.so 实测提取的虚表 RVA
inline constexpr std::uintptr_t kLevelRendererPlayerVtableRva = 0x11555b60;
inline constexpr std::uintptr_t kLocalPlayerVtableRva         = 0x11574998;
inline constexpr std::uintptr_t kMovePlayerPacketVtableRva    = 0x1169b898;
inline constexpr std::uintptr_t kPlayerVtableRva              = 0x11803d50;

} // namespace bedrock_tweak::offsets
