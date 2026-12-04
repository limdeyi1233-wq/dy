#include "mod/RuntimeProbe.h"
#include "mod/Offsets_1_21_130_3.h"
#include <cstring>
#include <link.h>
#include <string_view>

namespace bedrock_tweak {

namespace {

struct ProbeCtx {
    std::uintptr_t base = 0;
};

int phdrCallback(struct dl_phdr_info* info, size_t /*size*/, void* data) {
    if (!info || !info->dlpi_name) return 0;
    std::string_view name(info->dlpi_name);
    if (name.find("libminecraftpe.so") != std::string_view::npos) {
        auto* ctx = static_cast<ProbeCtx*>(data);
        ctx->base = static_cast<std::uintptr_t>(info->dlpi_addr);
        return 1;
    }
    return 0;
}

void checkOneVtable(
    ll::mod::NativeMod& mod,
    std::uintptr_t      base,
    std::uintptr_t      vtableRva,
    const char*         expectedRttiName
) {
    auto& logger = mod.getLogger();
    const auto* vt = reinterpret_cast<const std::uintptr_t*>(base + vtableRva);
    // Itanium C++ ABI: vt[-1] points to std::type_info, and type_info[1] points to __type_info_name
    const auto* typeInfo = reinterpret_cast<const std::uintptr_t*>(vt[-1]);
    if (!typeInfo) {
        logger.warn("[Probe] {} typeinfo is null", expectedRttiName);
        return;
    }
    const char* rttiName = reinterpret_cast<const char*>(typeInfo[1]);
    if (rttiName && std::strcmp(rttiName, expectedRttiName) == 0) {
        logger.info("[Probe] {} vtable VERIFIED OK (vt=0x{:x}, slot0=0x{:x})", expectedRttiName, base + vtableRva, vt[0]);
    } else {
        logger.warn("[Probe] {} mismatch! got={}", expectedRttiName, rttiName ? rttiName : "<null>");
    }
}

} // namespace

std::uintptr_t RuntimeProbe::findMinecraftBase() {
    ProbeCtx ctx{};
    dl_iterate_phdr(phdrCallback, &ctx);
    return ctx.base;
}

void RuntimeProbe::verifyVtables(ll::mod::NativeMod& mod) {
    auto& logger = mod.getLogger();
    const std::uintptr_t base = findMinecraftBase();
    if (base == 0) {
        logger.error("[Probe] Could not locate libminecraftpe.so base address!");
        return;
    }
    logger.info("[Probe] libminecraftpe.so base = 0x{:x}", base);

    checkOneVtable(mod, base, offsets::kLocalPlayerVtableRva, "11LocalPlayer");
    checkOneVtable(mod, base, offsets::kPlayerVtableRva, "6Player");
    checkOneVtable(mod, base, offsets::kLevelRendererPlayerVtableRva, "19LevelRendererPlayer");
    checkOneVtable(mod, base, offsets::kMovePlayerPacketVtableRva, "16MovePlayerPacket");
}

} // namespace bedrock_tweak
