#include "ZDF.h"

namespace FunkDSP
{
ZDFFilterOnePole::ZDFFilterOnePole(float sample_rate, float cutoff)
  : sample_rate(sample_rate)
  , cutoff(cutoff)
  , s1(0.f)
{
  updateCoeffs();
}

ZDFFilterOnePole::~ZDFFilterOnePole() { }

void ZDFFilterOnePole::setCutoff(float cutoff) {
  this->cutoff = cutoff;
  updateCoeffs();
}

void ZDFFilterOnePole::setSampleRate(float sample_rate)
{
  this->sample_rate = sample_rate;
  updateCoeffs();
}

float ZDFFilterOnePole::tick(float input)
{
  float y1 = (input * g0 + s1) * g;
  s1 = 2 * y1 - s1;
  return y1;

}
} // namespace FunkDSP