#include "SpectrumPeak.h"

namespace FunkDSP
{
SpectrumPeak::SpectrumPeak(size_t size)
  : size(size)
  , input_index(0)
{
  cfg = kiss_fftr_alloc(size, 0, 0, 0);
  input_buffer = new float[size];
  output_buffer = new float[size];
  filter_buffer = new float[size];
  for (int i = 0; i < size; i++)
  {
    input_buffer[i] = 0;
    output_buffer[i] = 0;
    filter_buffer[i] = 0;
  }
  raw_freq = new kiss_fft_cpx[size];

}

void SpectrumPeak::tick(float input)
{
  input_buffer[input_index] = input;
  input_index = (input_index + 1) % size;
  if (input_index == 0)
  {
    //Window input buffer
    for (int i = 0; i < size; i++)
    {
      float m = (float)i / (float)(size - 1);
      input_buffer[i] = input_buffer[i] * hann(m);
    }

    float g = 0.33;

    kiss_fftr(cfg, input_buffer, raw_freq);
    for (int i = 0; i < size; i++)
    {
      float mag = sqrt(raw_freq[i].r * raw_freq[i].r + raw_freq[i].i * raw_freq[i].i) / size;
      float y1 = (mag * g + filter_buffer[i]) / (g + 1.f);
      filter_buffer[i] = 2 * y1 - filter_buffer[i];
      output_buffer[i] = y1;
    }
  }
}

SpectrumPeak::~SpectrumPeak() {
  delete[] input_buffer;
  delete[] output_buffer;
  delete[] filter_buffer;
}

} // namespace FunkDSP