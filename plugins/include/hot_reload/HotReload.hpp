#pragma once

#include <expected>
#include <filesystem>

#include <base/PluginBase.hpp>

enum class PluginLoadErrorId
{
    PLUGIN_NOT_FOUND,
    MEMFD_CREATE_FAILED,
    PLUGIN_COPY_FAILED,
    LSEEK_FAILED,
    SEAL_FAILED,
    PLUGIN_LOAD_FAILED,
    PLUGIN_SYMBOLS_MISSING,
    PLUGIN_ABI_MISMATCH,
};

struct PluginLoadError
{
    PluginLoadErrorId id;
    std::string message;
};

struct PluginHandle
{
  public:
    using CreateFn = PluginBase *(*)();
    using DestroyFn = void (*)(PluginBase *);
    using GetPluginAbiFn = const char *(*)();

    std::filesystem::path loadedPath{};
    int fileDescriptor = -1;
    void *so = nullptr;
    PluginBase *instance = nullptr;
    CreateFn create = nullptr;
    DestroyFn destroy = nullptr;
    const char *abiVersion = "";
    const char *pluginName = "";
};

using PluginLoadResult = std::expected<PluginHandle, PluginLoadError>;

auto loadPlugin(const std::filesystem::path &path) -> PluginLoadResult;
auto unloadPlugin(PluginHandle &handle) -> void;
