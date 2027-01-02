# raylib

English | [简体中文](README.zh-CN.md)

Raylib 5.5 dynamic FFI bindings and idiomatic 2D/3D graphics, input, and audio wrapper for [Lin](https://github.com/linlang-dev/lin) (`>= 0.22.0`).

## Requirements

- **Lin**: `>= 0.22.0`
- **Dependency**: `"lin-community/dynload" = ">=0.1.7"`

## Installation

```toml
[dependencies]
"lin-community/raylib" = ">=0.1.7"
```

## Features

- **Zero compile-time C toolchain dependency**: loads the Raylib 5 shared library at runtime via `core.ffi` C ABI bindings and `std.ffi`/`std.alloc` C-string helpers (`LoadLibraryA` on Windows, `dlopen` on Linux/macOS).
- **Exact C ABI layout**: `@ReprC` definitions for `Vector2`, `Vector3`, `Vector4`/`Quaternion`, `Matrix`, `Color`, `Rectangle`, `Image`, `Texture`/`Texture2D`/`TextureCubemap`, `RenderTexture`/`RenderTexture2D`, `GlyphInfo`, `Font`, `Camera2D`, `Camera3D`/`Camera`, `Wave`, `AudioStream`, `Sound`, and `Music`.
- **273 Dynamic Raylib 5.5 Symbols & RAII Wrappers (`src/bindings.lin`, `src/api_ext.lin`, `src/wrappers.lin`)**: covers 2D/3D drawing, textures, render textures, shaders, fonts, audio, models, cameras, and input, with RAII wrappers (`ManagedTexture`, `ManagedRenderTexture`, `ManagedShader`, `ManagedFont`, `ManagedSound`, `ManagedMusic`, `ManagedModel`, `ManagedCamera2D`, `ManagedCamera3D`).
- **Native ARM64 AAPCS64/DarwinPCS By-Value C ABI**: calls all `@ReprC` struct and HFA parameters directly by value (including >8-float stack-spilled `DrawTexturePro` and `DrawModelEx`), verified with C-side value assertions on `aarch64-macos`.
- **Ergonomic Lin API**: `Raylib`, `Window` (`defer win.Close()`), `Audio` (`defer audio.Close()`), `win.DrawFrame(...)`, automatic C-string marshalling, standard Raylib color presets (`WHITE()`, `BLACK()`, `RED()`, `RAYWHITE()`, etc.), and vector/rectangle/camera/matrix math helpers.
- **Headless-safe**: `IsAvailable()` and structured `LoadError` (`ERR_LIBRARY_NOT_FOUND` / `ERR_SYMBOL_NOT_FOUND`) allow graceful detection in CI and headless environments.
- **Checked Initialization & Resource Loading**: `TryOpenWindow` / `TryOpenAudio` (and `Window.OpenWith` / `Audio.OpenWith`) return `ERR_INIT_FAILED` when `IsWindowReady` / `IsAudioDeviceReady` fails; `TryLoadTexture` / `TryLoadFont` / `TryLoadSound` / `TryLoadMusicStream` return `ERR_RESOURCE_LOAD_FAILED` on empty/invalid resources, with `Is*Valid` and `Empty*` helpers.

## Library Resolution

At runtime, `CandidateLibraryPaths` searches in order:

1. Explicit `overridePath` passed to `Raylib.LoadFrom(path)` / `LoadApi(path)`
2. Environment variable `LIN_RAYLIB_LIB`
3. Platform defaults:
   - **Windows**: `raylib.dll`, `libraylib.dll`
   - **macOS**: `libraylib.5.dylib`, `libraylib.dylib`, `/opt/homebrew/lib/libraylib.dylib`, `/usr/local/lib/libraylib.dylib`
   - **Linux**: `libraylib.so.550`, `libraylib.so.5`, `libraylib.so`, `/usr/lib/libraylib.so`, `/usr/local/lib/libraylib.so`

## Windows x64 runtime

The Lin package loads Raylib through `core.ffi` and `std.ffi`. It has no dependency on the separate
`lin-community/glfw` package. The desktop build below compiles the native GLFW
sources shipped with Raylib into `raylib.dll` through `rglfw.c`. No separate
`glfw3.dll` is required.

To build the optional runtime, use Windows PowerShell 5.1 or PowerShell 7 with
`tar.exe` and x64 MinGW-w64 `gcc.exe` on PATH. From this repository, run

```powershell
.\scripts\build_shared.ps1
$env:LIN_RAYLIB_LIB = (Resolve-Path .\.lin\native\win64\raylib.dll).Path
lin test --no-cache -v .
```

Use `-OutDir <application-directory>` to copy the DLL and both upstream license
files next to an executable. The binding also accepts a prebuilt Raylib 5 library.
Only DLLs built with the [runtime script](scripts/build_shared.ps1) include this
repository's Win32 fix. Changing the Lin package alone leaves other binaries intact.

The first build downloads [Raylib 5.5](https://github.com/raysan5/raylib/tree/5.5)
and checks the archive's SHA-256 before extraction. For an offline build, place the
[source ZIP](https://codeload.github.com/raysan5/raylib/zip/refs/tags/5.5) at
`.lin/native/raylib-src-5.5.zip`. Set `-CacheDir` to move the cache. Changes to the
script, regression test or output files trigger a rebuild. Use `-Force` after a
compiler upgrade.

### Win32 focus changes

When GLFW checks for missed modifier releases, the active HWND can belong to a
different GLFW instance. A window property can then contain a pointer that is
invalid for the polling instance. The build patches only the cached copy of
`_glfwPollEventsWin32` to match the HWND against the current instance's window
list. It skips unmatched handles and preserves normal Shift and Windows key releases.

The [headless regression test](scripts/tests/win32_poll.c) compiles the actual
`rglfw.c` with simulated Win32 inputs. It checks empty lists, missing focus,
foreign and removed windows, and key handling on two local windows. A fresh
build runs this test before linking the DLL. No desktop or input device is needed.

## Quick Start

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

## Regenerating Bindings

`src/bindings.lin` is generated directly from `headers/raylib.h` using `bindgen` in dynamic mode:

```sh
bindgen --mode dynamic \
  --input headers/raylib.h \
  --output src/bindings.lin \
  --lib raylib \
  --libs libraylib.so.550,libraylib.so.5,libraylib.5.dylib \
  --env LIN_RAYLIB_LIB \
  --rename keep
```

## Development & Verification

```sh
lin fmt --check .
lin check --deny-warnings --include-tests .
lin test --no-cache -v .
lin test --no-cache --opt speed -v .
lin test --no-cache --race .
lin test --no-cache --ubsan .
```

## Benchmarks (`Lin 0.22.0`)

Measured on `aarch64-macos` (`v0.1.8`, `lin bench --opt speed --time 100ms --samples 3 .`; `303/303` audited `// SAFETY:` sites):

| Benchmark | Median | B/op | allocs/op |
| :--- | :---: | :---: | :---: |
| `BenchCandidateLibraryPaths` | `1.7 us` | `226 B` | `4` |
| `BenchColorAndAlphaOps` | `30.5 ns` | `0 B` | `0` |
| `BenchVec2Math1k` | `9.5 us` | `0 B` | `0` |

## License

Apache-2.0. See [LICENSE](LICENSE).
