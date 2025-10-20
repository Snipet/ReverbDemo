#pragma once
#include <cmath>

namespace FunkDSP
{
class ZDFFilterOnePole
{
public:
  ZDFFilterOnePole(float sample_rate, float cutoff);
  ~ZDFFilterOnePole();
  float tick(float input);
  void setSampleRate(float sample_rate);
  void setCutoff(float cutoff);


private:
  float sample_rate;
  float g;
  float g0;
  float s1;
  float cutoff;

  void updateCoeffs() {
    g0 = std::tan(3.1415926535897 * cutoff / sample_rate);
    g = 1.f / (g0 + 1.f);

  }
};
}