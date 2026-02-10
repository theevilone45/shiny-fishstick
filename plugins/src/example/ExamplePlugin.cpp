#include <example/ExmaplePlugin.hpp>

#include <spdlog/spdlog.h>

void ExamplePlugin::initialize()
{
    spdlog::info("ExamplePlugin initialized");
}

void ExamplePlugin::update()
{
    spdlog::info("ExamplePlugin updated");
}

void ExamplePlugin::shutdown()
{
    spdlog::info("ExamplePlugin shutdown");
}

PLUGIN_EXPORT(ExamplePlugin, "1.0.0")