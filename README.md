# shiny-fishstick
Modern **C++23 project template** built with **CMake**, designed around a **plugin architecture** with **hot-reload support** for shared libraries (`.so` on Linux).

### What it includes
- A main app (`app/src/main.cpp`) using **raylib** for a simple window/UI loop.
- A plugin system under `plugins/src`, including:
  - `example` plugin (`ExamplePlugin`)
  - `hot_reload` runtime loader (`dlopen`/`dlsym` based)
- External dependencies wired via CMake:
  - `raylib`
  - `argparse`
  - `spdlog`
  - `nlohmann_json`

### How it works (high level)
- The app loads `install/plugins/libExamplePlugin.so`.
- Plugin ABI/version is validated (`"1.0.0"`).
- The plugin can be reloaded at runtime when pressing `R`.
- Hot-reload is implemented by copying the plugin `.so` to a unique temp file before loading, so updated binaries can be loaded fresh.

### Overall purpose
This template is a solid starter for building **extensible C++ applications** (e.g. tools, games, editors) where you want modular plugins and fast iteration through runtime reloads.