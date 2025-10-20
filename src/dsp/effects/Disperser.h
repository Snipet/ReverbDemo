#pragma once
#include <cmath>
#include "IPlug_include_in_plug_hdr.h"
#include "Oversampler.h"

using namespace iplug;


class Disperser
{
public:
  Disperser(float fs, const size_t& size);
  ~Disperser();

  void ProcessBlock(double** inputs, double** outputs, int nFrames);
  inline double TickLeft(double input);
  inline double TickRight(double input);

private:
  float* conv_kernel;
  float* left_history;
  float* right_history;
  float sample_rate;
  size_t conv_size;
  size_t conv_index_left;
  size_t conv_index_right;
  OverSampler<sample> left_oversample{kNone, true, 1};
  OverSampler<sample> right_oversample{kNone, true, 1};

  void create_kernel();
};