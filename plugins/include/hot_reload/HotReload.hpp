#pragma once

#include <filesystem>
#include <optional>

#include <base/PluginBase.hpp>

class PluginHandle
{
  public:
    PluginBase *get() const;

  private:
    using CreateFn = PluginBase *(*)();
    using DestroyFn = void (*)(PluginBase *);

    void *so = nullptr;
    PluginBase *instance = nullptr;
    std::filesystem::path loadedPath;

    CreateFn create = nullptr;
    DestroyFn destroy = nullptr;
    
    friend std::optional<PluginHandle> loadPlugin(const std::filesystem::path &path);
    friend void unloadPlugin(PluginHandle &handle);
};

std::optional<PluginHandle> loadPlugin(const std::filesystem::path &path);
void unloadPlugin(PluginHandle &handle);