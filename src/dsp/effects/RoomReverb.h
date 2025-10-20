#pragma once
#include "../FDN.h"
#include "../filters/Allpass.h"

namespace FunkDSP
{
class RoomReverb
{
public:
  RoomReverb(double sample_rate);
  ~RoomReverb();

  void processBlock(double** inputs, double** outputs, int nFrames);
  void setSampleRate(double newSampleRate);
  //void setDecaySeconds(double seconds);


private:
  FDN* early_fdn;
  FDN** late_fdns;
  double sample_rate;
  unsigned int num_late_fdns;
  double* signal_vector;
  AllpassFilter** left_allpass;
  AllpassFilter** right_allpass;
};
}