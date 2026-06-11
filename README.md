# UE

`UEProject` —— 一个基于 Unreal Engine 5 的空白 C++ 工程模板。

## 工程结构

```
UEProject.uproject        # 工程描述文件 (JSON)
Config/                   # 默认配置 (Engine / Game / Input / Editor)
Source/                   # C++ 源码
  UEProject.Target.cs        # Game 构建目标
  UEProjectEditor.Target.cs  # Editor 构建目标
  UEProject/
    UEProject.Build.cs       # 模块构建规则
    UEProject.cpp/.h         # 主模块实现
    UEProjectGameModeBase.*  # 默认 GameMode
Content/                  # 资源 (.umap / .uasset)
```

## 构建与运行

需要本地安装 **Unreal Engine 5.3**（包含 `UnrealBuildTool`）。

- 生成 IDE 工程文件并构建（Linux）：
  ```bash
  "$UE_ROOT/Engine/Build/BatchFiles/Linux/GenerateProjectFiles.sh" -project="$(pwd)/UEProject.uproject" -game
  "$UE_ROOT/Engine/Build/BatchFiles/Linux/Build.sh" UEProjectEditor Linux Development -project="$(pwd)/UEProject.uproject"
  ```
- 打开编辑器：
  ```bash
  "$UE_ROOT/Engine/Binaries/Linux/UnrealEditor" "$(pwd)/UEProject.uproject"
  ```

在 Windows / macOS 上，右键 `UEProject.uproject` 选择 *Generate Project Files*，再用 IDE 构建打开。
