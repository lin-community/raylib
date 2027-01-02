# raylib

[English](README.md) | 简体中文

面向 [Lin](https://github.com/linlang-dev/lin)（`>= 0.22.0`）的 Raylib 5.5 动态 FFI 绑定与惯用 2D/3D 图形、输入及音频封装库。

## 环境要求

- **Lin**：`>= 0.22.0`
- **依赖**：`"lin-community/dynload" = ">=0.1.7"`

## 安装

```toml
[dependencies]
"lin-community/raylib" = ">=0.1.7"
```

## 功能特性

- **零编译期 C 工具链依赖**：通过 `core.ffi` C ABI 绑定与 `std.ffi`/`std.alloc` C 字符串辅助（经由 `dynload` 在 Windows 上使用 `LoadLibraryA`，在 Linux/macOS 上使用 `dlopen`）于运行时动态加载 Raylib 5 共享库。
- **精确 C ABI 布局**：提供 `@ReprC` 结构体定义：`Vector2`、`Vector3`、`Vector4`/`Quaternion`、`Matrix`、`Color`、`Rectangle`、`Image`、`Texture`/`Texture2D`/`TextureCubemap`、`RenderTexture`/`RenderTexture2D`、`GlyphInfo`、`Font`、`Camera2D`、`Camera3D`/`Camera`、`Wave`、`AudioStream`、`Sound` 与 `Music`。
- **273 个 Raylib 5.5 动态符号与 RAII 封装（`src/bindings.lin`、`src/api_ext.lin`、`src/wrappers.lin`）**：覆盖 2D/3D 绘制、纹理、RenderTexture、着色器、字体、音频、模型、相机与输入，并提供 9 个托管 RAII 封装（`ManagedTexture`、`ManagedRenderTexture`、`ManagedShader`、`ManagedFont`、`ManagedSound`、`ManagedMusic`、`ManagedModel`、`ManagedCamera2D`、`ManagedCamera3D`）。
- **原生 ARM64 AAPCS64/DarwinPCS 按值 C ABI**：所有 `@ReprC` 结构体与 HFA 参数均直接按值调用（含超 8 浮点寄存器溢栈的 `DrawTexturePro` 与 `DrawModelEx`），并在 `aarch64-macos` 上通过 C 侧逐字段断言验证。
- **惯用 Lin API**：`Raylib`、`Window`（`defer win.Close()`）、`Audio`（`defer audio.Close()`）、`win.DrawFrame(...)`、自动 C 字符串转换、常用预设颜色（`WHITE()`、`BLACK()`、`RED()`、`RAYWHITE()` 等）以及向量/矩形/相机/矩阵数学工具。
- **无头 CI 安全**：`IsAvailable()` 与结构化 `LoadError`（`ERR_LIBRARY_NOT_FOUND` / `ERR_SYMBOL_NOT_FOUND`）支持在 CI 与无头环境中优雅检测。
- **受检初始化与资源加载**：`TryOpenWindow` / `TryOpenAudio`（以及 `Window.OpenWith` / `Audio.OpenWith`）在 `IsWindowReady` / `IsAudioDeviceReady` 失败时返回 `ERR_INIT_FAILED`；`TryLoadTexture` / `TryLoadFont` / `TryLoadSound` / `TryLoadMusicStream` 在资源无效时返回 `ERR_RESOURCE_LOAD_FAILED`，并提供 `Is*Valid` 与 `Empty*` 辅助。

## 动态库搜索顺序

运行时 `CandidateLibraryPaths` 按以下顺序查找：

1. 传入 `Raylib.LoadFrom(path)` / `LoadApi(path)` 的显式 `overridePath`
2. 环境变量 `LIN_RAYLIB_LIB`
3. 平台默认路径：
   - **Windows**：`raylib.dll`、`libraylib.dll`
   - **macOS**：`libraylib.5.dylib`、`libraylib.dylib`、`/opt/homebrew/lib/libraylib.dylib`、`/usr/local/lib/libraylib.dylib`
   - **Linux**：`libraylib.so.550`、`libraylib.so.5`、`libraylib.so`、`/usr/lib/libraylib.so`、`/usr/local/lib/libraylib.so`

## Windows x64 运行时构建（可选）

本包通过 `core.ffi` 与 `std.ffi` 动态加载 Raylib，不依赖 `lin-community/glfw`。仓库提供的 `scripts/build_shared.ps1` 会将 Raylib 自带的 `rglfw.c` 一并编入 `raylib.dll`，无需单独分发 `glfw3.dll`。

```powershell
.\scripts\build_shared.ps1
$env:LIN_RAYLIB_LIB = (Resolve-Path .\.lin\native\win64\raylib.dll).Path
lin test --no-cache -v .
```

首次构建会下载 Raylib 5.5 并校验 SHA-256，且在链接 DLL 前运行无头回归测试 [scripts/tests/win32_poll.c](scripts/tests/win32_poll.c)。

## 快速开始

```lin
import raylib

fun Main() {
	let win = match raylib.Window.Open(800, 450, "Lin + Raylib 5") {
		.Ok(w) => w
		.Err(err) => {
			Println("failed to load raylib: " + err.ToString())
			return
		}
	}
	defer {
		win.Close()
	}

	win.SetTargetFPS(60)
	for !win.ShouldClose() {
		win.DrawFrame(raylib.RAYWHITE(), (rl: raylib.Raylib) => {
			rl.DrawText("Hello from Lin + Raylib 5!", 190, 200, 24, raylib.DARKGRAY())
			rl.DrawCircle(400, 300, 32.0, raylib.RED())
		})
	}
}
```

## 重新生成绑定

`src/bindings.lin` 由 `bindgen` 动态模式从 `headers/raylib.h` 生成：

```sh
bindgen --mode dynamic \
  --input headers/raylib.h \
  --output src/bindings.lin \
  --lib raylib \
  --libs libraylib.so.550,libraylib.so.5,libraylib.5.dylib \
  --env LIN_RAYLIB_LIB \
  --rename keep
```

## 性能基准（`Lin 0.22.0`）

在 `aarch64-macos` 上实测（`v0.1.8`，`lin bench --opt speed --time 100ms --samples 3 .`；`303/303` 处 `unsafe` 均附 `// SAFETY:` 审计注释）：

| 基准项 | 中位数 | B/op | allocs/op |
| :--- | :---: | :---: | :---: |
| `BenchCandidateLibraryPaths` | `1.7 us` | `226 B` | `4` |
| `BenchColorAndAlphaOps` | `30.5 ns` | `0 B` | `0` |
| `BenchVec2Math1k` | `9.5 us` | `0 B` | `0` |

## 开发与验证

```sh
lin fmt --check .
lin check --deny-warnings --include-tests .
lin test --no-cache -v .
lin test --no-cache --opt speed -v .
lin test --no-cache --race .
lin test --no-cache --ubsan .
```

## 许可证

Apache-2.0，详见 [LICENSE](LICENSE)。
