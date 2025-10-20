#pragma once
#include "DelayLine.h"
#include "constants/Matrix.h"
#include "constants/Primes.h"
#include "filters/ZDF.h"

#define FDN_SIZE 4 //Best size is 4

namespace FunkDSP
{

class FDN
{
public:
  FDN(size_t start_size_index, unsigned int mult, double fb, double dampFreq, double sample_rate);
  ~FDN();
  double tick(double* input);
  double tick(double input);
  void setSampleRate(double newSampleRate);
  void setFeedback(double fb);
  void setStartingSizeIndex(size_t index);
  void setDecayBySeconds(double seconds);
  double* getReadValues() { return read_values; }


private:

  int getPrimeIndex(int i);
  void updateDelayLineSizes();

  DelayLine<double>** delay_lines;
  double feedback;
  double* mixing_matrix;
  double* read_values;
  double* write_values;
  double* temp_values;
  ZDFFilterOnePole** dampening_filters;
  double sample_rate;
  double damping_freq;
  size_t start_size_index;
  unsigned int mult;
};
} // namespace FunkDSP