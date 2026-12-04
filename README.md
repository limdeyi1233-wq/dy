# BedrockTweakNative (MCPE 1.21.130.3 · 验证版工程)

本工程已针对你提供的 **`1.21.130.3` `libminecraftpe.so` (`arm64-v8a`)** 填入实测提取的虚表（vtable）相对偏移，用于**第一步真机验证**：确认模组能正常编译、导入 LeviLauncher、读取配置，并在运行期准确命中 `LocalPlayer` / `Player` / `LevelRendererPlayer` / `MovePlayerPacket` 虚表。

## 使用步骤（GitHub Actions 云编译）

1. 在 GitHub 新建一个仓库，把本压缩包解压后的所有文件上传进去。
2. 打开仓库顶部的 **Actions** → 点击 **Build LeviPack** → **Run workflow**（或 push 后自动运行）。
3. 编译完成后，在最下方 **Artifacts** 下载 `.levipack` 文件。
4. 导入手机端 **LeviLauncher（1.21.130.3）** 并启动游戏。
5. 查看 LeviLauncher 模组日志，若看到以下输出即代表定位完全命中：
   - `[Probe] libminecraftpe.so base = 0x...`
   - `[Probe] 11LocalPlayer vtable VERIFIED OK`
   - `[Probe] 6Player vtable VERIFIED OK`
   - `[Probe] 19LevelRendererPlayer vtable VERIFIED OK`
   - `[Probe] 16MovePlayerPacket vtable VERIFIED OK`

验证通过后，就可以在此基础上安全挂载灵魂出窍与空中换鞘翅 Hook。
