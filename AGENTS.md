# AGENTS.md

## Cursor Cloud specific instructions

本仓库是一个 **Unreal Engine 5 C++ 工程**（`UEProject.uproject`，模块 `UEProject`，引擎关联 `5.3`）。

关键非显而易见事项：

- **云端 VM 不包含 Unreal Engine 本体。** 实际的编译（`UnrealBuildTool` / `Build.sh`）和编辑器运行（`UnrealEditor`）必须在已安装 UE 5.3 的机器上进行。云端只能做源码级编辑与结构校验，无法编译 UE 模块（C++ 依赖引擎头文件，无法脱离引擎独立编译）。
- 没有需要安装的语言依赖；不需要更新脚本。工程文件全部为文本（`.uproject` 为 JSON，`Config/*.ini`，`Source/*.cs` 为 C# 构建脚本，`Source/UEProject/*` 为 C++）。
- **工程内部一致性快速校验**（无需引擎，可在云端运行）：
  ```bash
  python3 -c "import json; json.load(open('UEProject.uproject'))"   # .uproject JSON 合法性
  ```
  修改模块名/类名时，需保持以下处保持一致：`UEProject.uproject` 的 `Modules[].Name`、`Source/<Module>/` 目录、`*.Build.cs` 类名、`*.Target.cs` 的 `ExtraModuleNames`、`UEProject.cpp` 的 `IMPLEMENT_PRIMARY_GAME_MODULE`、GameMode 的 `<MODULE>_API` 宏，以及 `Config/DefaultEngine.ini` 的 `GlobalDefaultGameMode`。
- 构建/运行命令见 `README.md`（需本地 UE）。`Binaries/ Build/ Intermediate/ Saved/ DerivedDataCache/` 等均为生成目录，已在 `.gitignore` 中忽略，不要提交。
