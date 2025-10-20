#pragma once
#include "kiss_fftr.h"
#include <cmath>
#ifndef M_PI
#define M_PI 3.1415926535897
#endif // !M_PI


namespace FunkDSP
{
class SpectrumPeak
{
public:
  SpectrumPeak(size_t size);
  ~SpectrumPeak();
  float* getOutputBuffer() { return output_buffer; }
  void tick(float input);

private:
  kiss_fftr_cfg cfg;
  size_t size;
  float* output_buffer;
  float* input_buffer;
  float* filter_buffer;
  kiss_fft_cpx* raw_freq;
  int input_index;

  float hann(float x)
  {
    if (x < 0.0f || x > 1.0f)
      return 0.0f; // Outside valid range

    return 0.5f * (1.0f - std::cos(2.0f * static_cast<float>(M_PI) * x));
  }
};
}