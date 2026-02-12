#include <hot_reload/HotReload.hpp>

#include <dlfcn.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

#include <cstdio>
#include <cstring>
#include <expected>
#include <filesystem>

#include <spdlog/fmt/bundled/format.h>
#include <spdlog/spdlog.h>

namespace
{

const char *cCurrentAbiVersion = "1.0.0";
const char *cGetPluginAbiFnName = "get_plugin_abi_version";
const char *cCreatePluginFnName = "create_plugin";
const char *cDestroyPluginFn = "destroy_plugin";

auto createHandle(const std::filesystem::path &path) -> PluginLoadResult
{
    if (!std::filesystem::exists(path))
    {
        return std::unexpected(
            PluginLoadError{PluginLoadErrorId::PLUGIN_NOT_FOUND, "Plugin file not found: " + path.string()});
    }
    auto handle = PluginHandle{};
    handle.loadedPath = path;
    handle.pluginName = path.filename().c_str();
    return handle;
}

auto createMemoryFd(PluginHandle &&handle) -> PluginLoadResult
{
    int fd = memfd_create(handle.pluginName, MFD_CLOEXEC | MFD_ALLOW_SEALING);
    if (fd < 0)
    {
        return std::unexpected(
            PluginLoadError{PluginLoadErrorId::MEMFD_CREATE_FAILED,
                            fmt::format("Failed to create in memory file descriptor: {}", strerror(errno))});
    }
    handle.fileDescriptor = fd;
    return std::move(handle);
}

auto copyToFd(PluginHandle &&handle) -> PluginLoadResult
{
    int src = open(handle.loadedPath.c_str(), O_RDONLY);
    if (src < 0)
    {
        return std::unexpected(
            PluginLoadError{PluginLoadErrorId::PLUGIN_COPY_FAILED,
                            fmt::format("Failed to open plugin file for reading: {}", strerror(errno))});
    }

    char buf[1 << 16];
    ssize_t r;
    while ((r = read(src, buf, sizeof(buf))) > 0)
    {
        ssize_t off = 0;
        while (off < r)
        {
            ssize_t w = write(handle.fileDescriptor, buf + off, static_cast<size_t>(r - off));
            if (w < 0)
            {
                const auto err = errno;
                close(src);
                return std::unexpected(
                    PluginLoadError{PluginLoadErrorId::PLUGIN_COPY_FAILED,
                                    fmt::format("Failed to copy plugin to volatile location: {}", strerror(err))});
            }
            off += w;
        }
    }
    close(src);
    if (r < 0)
    {
        return std::unexpected(
            PluginLoadError{PluginLoadErrorId::PLUGIN_COPY_FAILED, fmt::format("Reding last chunk failed")});
    }

    return std::move(handle);
}

auto rewindToStart(PluginHandle &&handle) -> PluginLoadResult
{
    if (lseek(handle.fileDescriptor, 0, SEEK_SET) < 0)
    {
        return std::unexpected(PluginLoadError{PluginLoadErrorId::LSEEK_FAILED, fmt::format("Rewinding failed")});
    }
    return std::move(handle);
}

auto sealFd(PluginHandle &&handle) -> PluginLoadResult
{
    if (fcntl(handle.fileDescriptor, F_ADD_SEALS, F_SEAL_SHRINK | F_SEAL_GROW | F_SEAL_WRITE) < 0)
    {
        return std::unexpected(
            PluginLoadError{PluginLoadErrorId::SEAL_FAILED,
                            fmt::format("Adding sealing flags to file descriptor failed: {}", strerror(errno))});
    }
    return std::move(handle);
}

auto loadSharedObject(PluginHandle &&handle) -> PluginLoadResult
{
    char path[64];
    snprintf(path, sizeof(path), "/proc/self/fd/%d", handle.fileDescriptor);
    auto so = dlopen(path, RTLD_NOW);
    if (!so)
    {
        return std::unexpected(PluginLoadError{PluginLoadErrorId::PLUGIN_LOAD_FAILED,
                                               fmt::format("Failed to call dlopen on plugin from: {}", path)});
    }
    
    handle.so = so;

    return std::move(handle);
}

auto verifyAbiVersion(PluginHandle &&handle) -> PluginLoadResult
{
    auto abi = (PluginHandle::GetPluginAbiFn)dlsym(handle.so, cGetPluginAbiFnName);

    if (!abi)
    {
        return std::unexpected(PluginLoadError{PluginLoadErrorId::PLUGIN_ABI_MISMATCH,
                                               fmt::format("Missing symbols from plugin: [abi()]")});
    }

    if (const auto &abiVer = abi(); strcmp(abiVer, cCurrentAbiVersion) != 0)
    {
        dlclose(handle.so);
        return std::unexpected(PluginLoadError{
            PluginLoadErrorId::PLUGIN_ABI_MISMATCH,
            fmt::format("ABI version mismatch: [current]=[{}], [plugin]=[{}]", cCurrentAbiVersion, abiVer)});
    }
    handle.abiVersion = cCurrentAbiVersion;
    return std::move(handle);
}

auto populateSymbols(PluginHandle &&handle) -> PluginLoadResult
{
    auto create = (PluginHandle::CreateFn)dlsym(handle.so, cCreatePluginFnName);
    auto destroy = (PluginHandle::DestroyFn)dlsym(handle.so, cDestroyPluginFn);

    if (!create || !destroy)
    {
        dlclose(handle.so);
        return std::unexpected(PluginLoadError{PluginLoadErrorId::PLUGIN_SYMBOLS_MISSING,
                                               fmt::format("Missing symbols from plugin: [create()]={} [destroy()]={}",
                                                           static_cast<bool>(create), static_cast<bool>(destroy))});
    }

    handle.create = create;
    handle.destroy = destroy;

    return std::move(handle);
}

auto createInstance(PluginHandle &&handle) -> PluginLoadResult
{
    handle.instance = handle.create();
    handle.instance->initialize();

    return std::move(handle);
}

} // namespace

auto loadPlugin(const std::filesystem::path &path) -> PluginLoadResult
{
    return createHandle(path)
        .and_then(createMemoryFd)
        .and_then(copyToFd)
        .and_then(rewindToStart)
        .and_then(sealFd)
        .and_then(loadSharedObject)
        .and_then(verifyAbiVersion)
        .and_then(populateSymbols)
        .and_then(createInstance);
}

auto unloadPlugin(PluginHandle &handle) -> void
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
