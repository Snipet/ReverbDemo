#include "IPlugEffect.h"
#include "IControls.h"
#include "IPlug_include_in_plug_src.h"
#include "src/Logger.hpp"


IPlugEffect::IPlugEffect(const InstanceInfo& info)
  : iplug::Plugin(info, MakeConfig(kNumParams, kNumPresets))
{
  GetParam(kGain)->InitDouble("Gain", 0., 0., 100.0, 0.01, "%");
  GetParam(kMasterVerbSize)->InitDouble("Size", 50., 0., 100., 0.01, "%");
  GetParam(kDecay)->InitDouble("Decay", 3., 0.1, 10., 0.01, "s");
  GetParam(kDampening)->InitDouble("Dampening", 8000., 40., 22000., 0.01, "Hz");
  GetParam(kReflectionMix)->InitPercentage("Reflection Mix", 50.);
  sample_rate = 44100.f;
  circle_center_x_ = 300.0f; // Half of window width
  circle_center_y_ = 300.0f; // Half of window height
  filter = new FunkDSP::AllpassFilter(1000, 0.4);
  reverb = new FunkDSP::RoomReverb(sample_rate);
  freq_analyzer = new FunkDSP::SpectrumPeak(2048);
  Logger::getInstance().init("C:/users/seant/Documents/Projects/audio/iPlug2/Examples/IPlugEffect/log.txt");
  Logger::getInstance().logGeneral(0, "User is performing an action.");
  PlugInterpreter* interpreter = new PlugInterpreter();
  //app = std::make_unique<IApp>((Plugin*)this);

  disperser = new Disperser(44100.f, 512 * 4);

}

IPlugEffect::~IPlugEffect() { delete freq_analyzer; }

void IPlugEffect::OnIdle() {}

void IPlugEffect::SetScreenScale(float scale) {
  // EditorResize((float)PLUG_WIDTH * scale, (float)PLUG_HEIGHT * scale);
  app->SetScale(scale);
}

bool IPlugEffect::EditorResize(int width, int height)
{
  app->Resize(width, height);
  return true;
}

void* IPlugEffect::OpenWindow(void* pParent)
{
  app = new IApp(this);
  app->SetFreqData(freq_analyzer->getOutputBuffer(), 2048);
  float scale = GetScaleForHWND((HWND)pParent);
  void* w = app->OpenWindow(pParent, PLUG_WIDTH * scale, PLUG_HEIGHT * scale);
  //app->SetScale(scale);
  return w;
}

void IPlugEffect::CloseWindow()
{
  app->CloseWindow();
  delete app;
}

#if IPLUG_DSP
void IPlugEffect::ProcessBlock(sample** inputs, sample** outputs, int nFrames)
{
  const double gain = GetParam(kGain)->Value() / 100.;
  const int nChans = NOutChansConnected();
  if ((int)GetSampleRate() != sample_rate)
  {
    sample_rate = static_cast<int>(GetSampleRate());
  }

  //for (int s = 0; s < nFrames; s++)
  //{
  //  double input = inputs[0][s];
  //  //double output = fdn1->tick(input);
  //  //double output2 = fdn2->tick(output);
  //  //double output3 = fdn3->tick(output);
  //  //output = (output2 + output3) * 0.5;
  //  double output = filter->tick(input);
  //  outputs[0][s] = output;
  //  outputs[1][s] = output;
  //}

  //reverb->processBlock(inputs, outputs, nFrames);
  disperser->ProcessBlock(inputs, outputs, nFrames);

  //Update analyzer
  for (int s = 0; s < nFrames; s++)
  {
    float input = (outputs[0][s] + outputs[1][s]) * 0.5f;
    freq_analyzer->tick(input);
  }
}
#endif
