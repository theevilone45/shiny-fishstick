#include <hot_reload/HotReload.hpp>

#include <dlfcn.h>

#include <chrono>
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

    // Copy to a unique temp file so dlopen always loads fresh code
    auto tempPath = std::filesystem::temp_directory_path() / (path.stem().string() + "_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".so");
    std::filesystem::copy_file(path, tempPath, std::filesystem::copy_options::overwrite_existing);
    handle.loadedPath = tempPath;

    handle.so = dlopen(tempPath.c_str(), RTLD_NOW);
    if (!handle.so)
    {
        spdlog::error("could not load plugin: {}", path.c_str());
        std::filesystem::remove(tempPath);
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
    if (!handle.loadedPath.empty())
    {
        std::filesystem::remove(handle.loadedPath);
    }
    handle = {};
}

PluginBase *PluginHandle::get() const
{
    return instance;
}
