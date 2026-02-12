# CppProjectTemplate

Modern **C++23** project template built with **CMake 4.1+**, featuring a **plugin architecture** with **hot-reload** support via `dlopen`/`memfd_create` on Linux.

## Features

- C++23 with GCC 15 / Clang 21
- CMake `FetchContent` for all dependencies — no system packages required
- Hot-reloadable shared-library plugins (`dlopen` + `memfd_create`)
- Abstract plugin interface with `PLUGIN_EXPORT` macro
- Raylib window with live plugin data display
- Press **R** at runtime to reload plugins without restarting demo application
- Nix flake dev environment

## Dependencies (fetched automatically)

| Library | Purpose |
|---------|---------|
| [raylib](https://github.com/raysan5/raylib) | Graphics / windowing |
| [spdlog](https://github.com/gabime/spdlog) | Logging |
| [nlohmann/json](https://github.com/nlohmann/json) | JSON parsing |
| [argparse](https://github.com/p-ranav/argparse) | CLI argument parsing |

## Build & Run

```bash

# Build everything and install to ./install
./build.sh

# Build specific targets only
./build.sh ExamplePlugin HotReload

# Run the application
./run.sh

# Clean build artifacts
./clean.sh
```

## Creating a Plugin

1. Create a header in `plugins/include/<name>/`:

```cpp
#pragma once
#include <base/PluginBase.hpp>

struct MyPluginData { /* your data */ };

class MyPlugin : public PluginBase {
public:
    void initialize() override;
    void update() override;
    void shutdown() override;
    void* data() override;
private:
    MyPluginData mData;
};
```

2. Create a `.cpp` in `plugins/src/<name>/` and export:

```cpp
#include <name/MyPlugin.hpp>

void MyPlugin::initialize() { /* ... */ }
void MyPlugin::update()     { /* ... */ }
void MyPlugin::shutdown()   { /* ... */ }
void* MyPlugin::data()      { return &mData; }

PLUGIN_EXPORT(MyPlugin, "1.0.0")
```

3. Add a `CMakeLists.txt` using the helper:

```cmake
add_plugin(MyPlugin
    SOURCES MyPlugin.cpp
)
```

## Hot Reload

While the app is running, rebuild and reinstall a plugin:

```bash
./build.sh MyPlugin
```

Then press **R** in the application window to reload all plugins live.