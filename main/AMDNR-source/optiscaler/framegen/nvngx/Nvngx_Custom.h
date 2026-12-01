#pragma once
#include "Nvngx_DllProxy.h"

// nvngx_dlssg replacement from custom/<name>/dlssg or a plugin
class Nvngx_Custom : public Nvngx_DllProxy
{
    std::string _name;

  protected:
    void LoadLibraries() override final;

  public:
    explicit Nvngx_Custom(std::string name) : _name(std::move(name)) { LoadLibraries(); }

    int getMaxFakeFramesCount() override { return reportedMaxFakeFrames > 0 ? reportedMaxFakeFrames : 1; }
    FGNvngxReplacement getType() override { return FGNvngxReplacement::Custom; }
};
