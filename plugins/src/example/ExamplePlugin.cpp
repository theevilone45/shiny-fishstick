#include <example/ExmaplePlugin.hpp>

#include <spdlog/spdlog.h>

void ExamplePlugin::initialize()
{
    spdlog::info("ExamplePlugin initialized");
    mData.name = "EXAMPLE543254324532";
}

void ExamplePlugin::update()
{
    spdlog::info("ExamplePlugin updated");
}

void ExamplePlugin::shutdown()
{
    spdlog::info("ExamplePlugin shutdown");
}

void* ExamplePlugin::data()
{
    return &mData;
}

PLUGIN_EXPORT(ExamplePlugin, "1.0.0")
