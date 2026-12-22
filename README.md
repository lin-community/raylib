# raylib

Raylib 5 dynamic FFI bindings and idiomatic 2D/3D graphics, input, and audio wrapper for [Lin](https://github.com/linlang-dev/lin).

## Features

- **Zero compile-time C toolchain dependency**: loads the Raylib 5 shared library at runtime via `core.ffi` C ABI bindings and `std.ffi`/`std.alloc` C-string helpers (`LoadLibraryA` on Windows, `dlopen` on Linux/macOS).
- **Exact C ABI layout**: `@ReprC` definitions for `Vector2`, `Vector3`, `Vector4`/`Quaternion`, `Matrix`, `Color`, `Rectangle`, `Image`, `Texture`/`Texture2D`/`TextureCubemap`, `RenderTexture`/`RenderTexture2D`, `GlyphInfo`, `Font`, `Camera2D`, `Camera3D`/`Camera`, `Wave`, `AudioStream`, `Sound`, and `Music`.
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
lin check --deny-warnings .
lin test --no-cache -v .
lin test --no-cache --race .
```

## License

Apache-2.0. See [LICENSE](LICENSE).
