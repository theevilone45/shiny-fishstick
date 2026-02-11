#pragma once

#include <base/PluginBase.hpp>

#include <string>

struct ExamplePluginData
{
    std::string name;
};

class ExamplePlugin : public PluginBase
{
  public:
    void initialize() override;
    void update() override;
    void shutdown() override;
    void *data() override;

private:
    ExamplePluginData mData;
};
