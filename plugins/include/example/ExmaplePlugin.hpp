#pragma once

#include <base/PluginBase.hpp>

#include <string>

class ExamplePlugin : public PluginBase
{
  public:
    ExamplePlugin();
    void initialize() override;
    void update() override;
    void shutdown() override;

private:
    std::string mText;
};
