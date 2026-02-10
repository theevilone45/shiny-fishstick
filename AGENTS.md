# AGENTS.md

## Overview
- CMake-based C++23 project with an `app` executable and loadable `plugins`.
- Uses `FetchContent` to bring in dependencies: `raylib`, `argparse`, `spdlog`, `nlohmann_json`.
- Build outputs go to `build/`, install prefix is `install/`.

## Structure
- `app/`: Main application target and sources (`app/src/main.cpp`).
- `plugins/`: Plugin framework, headers, and example plugin.
- `cmake/`: FetchContent wrappers (`raylib.cmake`, `argparse.cmake`, `spdlog.cmake`, `json.cmake`) and plugin helper (`plugin.cmake`).
- `resources/`: Runtime assets (installed to `install/resources`).
- `scripts/`: Auxiliary scripts (if any).
- Root scripts: `build.sh`, `run.sh`, `clean.sh`.

## Build & Run
- Build/install:
  - `build.sh` runs `cmake -B build && cmake --build build && cmake --install build --prefix install`.
- Run:
  - `run.sh` executes `./install/bin/CppProjectTemplate -f ./install/resources/test.md -w 800 -h 600`.

## Plugins
- Base interface: `plugins/include/base/PluginBase.hpp`.
- Example plugin: `plugins/include/example/ExmaplePlugin.hpp` and `plugins/src/example/ExamplePlugin.cpp`.
- CMake helper: `cmake/plugin.cmake` defines `add_plugin(...)` and links plugins against `raylib`, `spdlog::spdlog`, `nlohmann_json::nlohmann_json`.

## Notes
- The example plugin header `ExmaplePlugin.hpp` defines the export macro in-header; ensure the factory symbols are defined in exactly one translation unit per plugin.
