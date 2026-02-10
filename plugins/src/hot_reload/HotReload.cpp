#include <hot_reload/HotReload.hpp>

#include <dlfcn.h>

#include <cstring>
#include <filesystem>
#include <optional>

#include <spdlog/spdlog.h>

namespace
{
const char *cCurrentAbiVersion = "1.0.0";
const char *cGetPluginFnName = "get_plugin_abi_version";
const char *cCreatePluginFnName = "create_plugin";
const char *cDestroyPluginFn = "destroy_plugin";
} // namespace

std::optional<PluginHandle> loadPlugin(const std::filesystem::path &path)
{
    PluginHandle handle;

    if (!std::filesystem::exists(path))
    {
        spdlog::error("Plugin not found: {}", path.c_str());
        return std::nullopt;
    }

    handle.so = dlopen(path.c_str(), RTLD_NOW);
    if (!handle.so)
    {
        spdlog::error("could not load plugin: {}", path.c_str());
        return std::nullopt;
    }
    auto abi = (const char *(*)())dlsym(handle.so, cGetPluginFnName);
    if (!abi || strcmp(abi(), cCurrentAbiVersion) != 0)
    {
        spdlog::error("wrong ABI version detected while loading: {}", path.c_str());
        dlclose(handle.so);
        return std::nullopt;
    }

    handle.create = (PluginHandle::CreateFn)dlsym(handle.so, cCreatePluginFnName);
    handle.destroy = (PluginHandle::DestroyFn)dlsym(handle.so, cDestroyPluginFn);

    if (!handle.create || !handle.destroy)
    {
        spdlog::error("failed to load necessary functions from plugin");
        dlclose(handle.so);
        return std::nullopt;
    }

    handle.instance = handle.create();
    handle.instance->initialize();

    return handle;
}

void unloadPlugin(PluginHandle &handle)
{
    if (handle.instance)
    {
        handle.instance->shutdown();
        handle.destroy(handle.instance);
    }
    if (handle.so)
    {
        dlclose(handle.so);
    }
    handle = {};
}

PluginBase *PluginHandle::get() const
{
    return instance;
}
