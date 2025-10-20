#pragma once

#include "IPlug_include_in_plug_hdr.h"
#include "visage/windowing.h"
#include "visage/graphics.h"
#include "visage/app.h"
#include "src/graphics/IApp.h"
#include "src/dsp/DelayLine.h"
#include "src/dsp/FDN.h"
#include "src/dsp/filters/ZDF.h"
#include "src/dsp/filters/Allpass.h"
#include "src/dsp/effects/RoomReverb.h"
#include "src/dsp/analysis/SpectrumPeak.h"
#include "Params.h"
#include "src/scripting/Scripting.h"
#include "src/dsp/effects/Disperser.h"

const int kNumPresets = 1;

using namespace iplug;

class IPlugEffect final : public Plugin
{
public:
  IPlugEffect(const InstanceInfo& info);
  ~IPlugEffect();
  void* OpenWindow(void* pParent) override;
  bool EditorResize(int width, int height) override;
  void CloseWindow() override;
  void OnIdle() override;
  void SetScreenScale(float scale) override;


#if IPLUG_DSP // http://bit.ly/2S64BDd
  void ProcessBlock(sample** inputs, sample** outputs, int nFrames) override;
#endif

private:
  float circle_center_x_;
  float circle_center_y_; 
  //std::unique_ptr<visage::ApplicationWindow> app;
  IApp* app;
  FunkDSP::AllpassFilter* filter;
  int sample_rate;
  FunkDSP::RoomReverb* reverb;
  FunkDSP::SpectrumPeak* freq_analyzer;
  Disperser* disperser;
};
