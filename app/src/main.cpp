#include <hot_reload/HotReload.hpp>
#include <example/ExmaplePlugin.hpp>

#include <spdlog/spdlog.h>
#include <raylib.h>

#include <filesystem>

int main()
{
    const std::filesystem::path pluginPath = "install/plugins/libExamplePlugin.so";
    auto plugin = loadPlugin(pluginPath);
    if (!plugin)
    {
        spdlog::error("Failed to load plugin: {}", plugin.error().message);
    }

    const int width = 800;
    const int height = 600;
    const int fontSize = 40;

    InitWindow(width, height, "Hello World");
    SetTargetFPS(60);

    ExamplePluginData *plgData = nullptr;
    if (plugin)
    {
        plgData = static_cast<ExamplePluginData *>(plugin->instance->data());
    }

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_R))
        {
            if (plugin)
            {
                unloadPlugin(*plugin);
            }
            plugin = loadPlugin(pluginPath);
            if (plugin)
            {
                plgData = static_cast<ExamplePluginData *>(plugin->instance->data());
            }
            else
            {
                spdlog::error("failed to reload plugin");
                plgData = nullptr;
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (plgData)
        {
            const int textWidth = MeasureText(plgData->name.c_str(), fontSize);
            const int x = (width - textWidth) / 2;
            const int y = (height - fontSize) / 2;
            DrawText(plgData->name.c_str(), x, y, fontSize, DARKGRAY);
        }
        else
        {
            const char *message = "Plugin not loaded";
            const int textWidth = MeasureText(message, fontSize);
            const int x = (width - textWidth) / 2;
            const int y = (height - fontSize) / 2;
            DrawText(message, x, y, fontSize, DARKGRAY);
        }

        EndDrawing();
    }

    CloseWindow();
    if (plugin)
    {
        unloadPlugin(*plugin);
    }
    return 0;
}

