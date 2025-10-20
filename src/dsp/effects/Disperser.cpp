#include "Disperser.h"
#include "kiss_fftr.h"
#include <complex>

#ifndef M_PI
#define M_PI 3.1415926535897
#endif

Disperser::Disperser(float fs, const size_t& size)
{
  conv_size = size;
  left_history = new float[conv_size];
  right_history = new float[conv_size];
  conv_kernel = new float[conv_size];
  sample_rate = fs;
  conv_index_left = 0;
  conv_index_right = 0;

  for (int i = 0; i < conv_size; ++i)
  {
    left_history[i] = 0;
    right_history[i] = 0;
    conv_kernel[i] = 0;
  }

  left_oversample.SetOverSampling(EFactor::k2x);
  right_oversample.SetOverSampling(EFactor::k2x);
  create_kernel();
}

Disperser::~Disperser() {

}


double Disperser::TickLeft(double input)
{
  float inL = (float)input;
  float d = 1.f / (float)(conv_size / 32);
  left_history[conv_index_left] = inL;
  conv_index_left = (conv_index_left + 1) % conv_size;
  size_t index = conv_index_left;
  float acc = 0;
  for (int i = 0; i < conv_size; i++)
  {
    index = index != 0 ? index - 1 : conv_size - 1;
    acc += left_history[index] * conv_kernel[i];
  }
  return static_cast<double>(acc * d);

}

double Disperser::TickRight(double input)
{
  float inR = (float)input;
  float d = 1.f / (float)(conv_size / 32);
  right_history[conv_index_right] = inR;
  conv_index_right = (conv_index_right + 1) % conv_size;
  size_t index = conv_index_right;
  float acc = 0;
  for (int i = 0; i < conv_size; i++)
  {
    index = index != 0 ? index - 1 : conv_size - 1;
    acc += right_history[index] * conv_kernel[i];
  }


  return static_cast<double>(acc * d);
}
void Disperser::ProcessBlock(double** inputs, double** outputs, int nFrames)
{
  float d = 1.f / (float)(conv_size / 32);
  for (int s = 0; s < nFrames; s++)
  {
    //float inL = inputs[0][s];
    //float inR = inputs[1][s];

    //left_history[conv_index] = inL;
    //right_history[conv_index] = inR;
    //conv_index = (conv_index + 1) % conv_size;

    //size_t index = conv_index;
    //float acc = 0;
    //for (int i = 0; i < conv_size; i++)
    //{
    //  index = index != 0 ? index - 1 : conv_size - 1;
    //  acc += left_history[index] * conv_kernel[i];
    //}

    //float convLeft = acc * d;

    //index = conv_index;
    //acc = 0;
    //for (int i = 0; i < conv_size; i++)
    //{
    //  index = index != 0 ? index - 1 : conv_size - 1;
    //  acc += right_history[index] * conv_kernel[i];
    //}

    //float convRight = acc * d;
    //outputs[0][s] = (double)convLeft;
    //outputs[1][s] = (double)convRight;
    outputs[0][s] = left_oversample.Process(inputs[0][s], [this](sample input) { return TickLeft(input); });
    //outputs[1][s] = // right_oversample.Process(inputs[1][s], [this](sample input) { return TickRight(input); });
    outputs[1][s] = outputs[0][s];
  }
}


void Disperser::create_kernel()
{
  float phase = 0;
  float freq = 1.f;
  float freq_decr = 1.f / (float)(conv_size - 2);
  for (int i = 0; i < conv_size; ++i)
  {
    float k = ((float)(conv_size - i - 1) / (float)conv_size);
    conv_kernel[i] = cos(phase * M_PI) * k;
    float num_octaves = log2(22050.f / 20.f);
    freq = 20.f * pow(2.f, k * num_octaves) / 22050.f;
    phase += freq;
  }

  kiss_fftr_cfg fft_forward = kiss_fftr_alloc(conv_size, 0, 0, 0);
  kiss_fftr_cfg fft_backward = kiss_fftr_alloc(conv_size, 1, 0, 0);
  kiss_fft_cpx* complex_data = new kiss_fft_cpx[conv_size];
  kiss_fftr(fft_forward, conv_kernel, complex_data);

  size_t crossover_start = conv_size / 8 / 2;
  size_t crossover_end = crossover_start * 4;

  for (int i = 0; i < conv_size / 2; i++)
  {
    float w = 0;
    if (i > crossover_start && i <= crossover_end)
    {
      size_t diff = i - crossover_start;
      w = (float)diff / (float)(crossover_end - crossover_start);
    }
    else if (i > crossover_end)
    {
      w = 1.f;
    }
    w = 1.f;

    std::complex wet = std::complex<float>(1.f, 0.f) * w;
    std::complex dry = std::complex<float>(complex_data[i].r, complex_data[i].i) * (1.f - w);
    std::complex result = wet + dry;
    complex_data[i].r = result.real();
    complex_data[i].i = result.imag();

    if (i != 0)
    {
      complex_data[conv_size - i].r = std::conj(result).real();
      complex_data[conv_size - i].i = std::conj(result).imag();
    }
    
  }
  kiss_fftri(fft_backward, complex_data, conv_kernel);

  for (int i = 0; i < conv_size; i++)
  {
    conv_kernel[i] /= (float)conv_size;
  }


  kiss_fft_free(fft_forward);
  kiss_fft_free(fft_backward);
}