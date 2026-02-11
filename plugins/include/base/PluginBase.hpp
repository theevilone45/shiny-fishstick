#pragma once

class PluginBase
{
  public:
    virtual ~PluginBase() = default;
    virtual void initialize() = 0;
    virtual void update() = 0;
    virtual void shutdown() = 0;
    virtual void* data() = 0;
};

#define PLUGIN_EXPORT(PluginClass, AbiVersion)                                                                         \
    extern "C" PluginBase *create_plugin()                                                                             \
    {                                                                                                                  \
        return new PluginClass();                                                                                      \
    }                                                                                                                  \
    extern "C" void destroy_plugin(PluginBase *plugin)                                                                 \
    {                                                                                                                  \
        delete plugin;                                                                                                 \
    }                                                                                                                  \
    extern "C" const char *get_plugin_abi_version()                                                                    \
    {                                                                                                                  \
        return AbiVersion;                                                                                             \
    }
