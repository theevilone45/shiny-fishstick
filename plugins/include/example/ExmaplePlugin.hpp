#pragma once

#include <base/PluginBase.hpp>

class ExamplePlugin : public PluginBase
{
  public:
    void initialize() override;
    void update() override;
    void shutdown() override;
};
