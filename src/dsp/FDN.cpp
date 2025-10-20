#include "FDN.h"
#include "IPlug_include_in_plug_hdr.h"

#define RT60_AMP 0.001f

namespace FunkDSP
{

FDN::FDN(size_t start_size_index, unsigned int mult, double fb, double dampFreq, double sample_rate)
  : delay_lines(nullptr)
  , mixing_matrix(nullptr)
  , feedback(fb)
  , damping_freq(dampFreq)
  , mult(mult)
  , start_size_index(start_size_index)
  , sample_rate(0.f)
{
  mixing_matrix = new double[FDN_SIZE * FDN_SIZE];
  for (int i = 0; i < FDN_SIZE * FDN_SIZE; i++)
  {
    mixing_matrix[i] = houseHolderOnes4[i];
  }

  delay_lines = new DelayLine<double>*[FDN_SIZE];
  dampening_filters = new ZDFFilterOnePole*[FDN_SIZE];
  for (int i = 0; i < FDN_SIZE; i++)
  {
    //int length = primes[start_size_index + i * mult];
    //delay_lines[i] = new DelayLine<double>(length, 500.f);
    delay_lines[i] = new DelayLine<double>(500.f);
    delay_lines[i]->setModDepth(20.f);

    dampening_filters[i] = new ZDFFilterOnePole(sample_rate, damping_freq);
  }

  setSampleRate(sample_rate);

  read_values = new double[FDN_SIZE];
  write_values = new double[FDN_SIZE];
  temp_values = new double[FDN_SIZE];

  for (int i = 0; i < FDN_SIZE; i++)
  {
    read_values[i] = 0.f; 
    write_values[i] = 0.f;
    temp_values[i] = 0.f;
  }
}

void FDN::setSampleRate(double newSampleRate)
{
  if (newSampleRate != sample_rate)
  {
    sample_rate = newSampleRate;
    for (int i = 0; i < FDN_SIZE; i++)
    {
      dampening_filters[i]->setSampleRate(sample_rate);
      delay_lines[i]->setModInc(0.5f / sample_rate);
    }
    updateDelayLineSizes();
  }
}

void FDN::setFeedback(double fb) { feedback = fb; }
void FDN::setStartingSizeIndex(size_t index) {
  start_size_index = index;
  updateDelayLineSizes();
}

double FDN::tick(double input)
{
  for (int i = 0; i < FDN_SIZE; i++)
  {
    temp_values[i] = input;
  }
  return tick(temp_values);
}

double FDN::tick(double* input) {
  //Read current values from delay line
  for (int i = 0; i < FDN_SIZE; i++)
  {
    read_values[i] = delay_lines[i]->read();
  }

  for (int i = 0; i < FDN_SIZE; i++)
  {
    double out_val = 0.f;
    for (int j = 0; j < FDN_SIZE; j++)
    {
      out_val += mixing_matrix[j + i * 4] * read_values[j];
    }
    write_values[i] = out_val * feedback;
  }

  double gain = 1.f;

  for (int i = 0; i < FDN_SIZE; i++)
  {
    double write_val = write_values[i] * gain;
    write_val = dampening_filters[i]->tick(write_val) + input[i]; //IF SHIT HITS THE FAN THIS IS WHY
    //double write_val = write_values[i] * gain + input[i];
    //write_val = dampening_filters[i]->tick(write_val);
    delay_lines[i]->write(write_val);
    delay_lines[i]->update();
  }

  double output = 0.f;
  for (int i = 0; i < FDN_SIZE; i++)
  {
    output += read_values[i];
  }

  return output * (1.f / (double)FDN_SIZE);

}

void FDN::setDecayBySeconds(double seconds) {
  size_t max_len = 0;
  for (int i = 0; i < FDN_SIZE; i++)
  {
    max_len = std::max(max_len, delay_lines[i]->getLength());
  }

  double n = sample_rate /(double) max_len; //Number of times the delay line loops per second
  double exp = 1.f / (n * seconds);
  feedback = pow(RT60_AMP, exp);
}


//TESTED - works so far
int FDN::getPrimeIndex(int n) {
  int index = start_size_index + n * mult;
  double fs_scale = sample_rate / 44100.f; //Scale relative to 44.1kHz
  if (std::fabs(fs_scale - 1.f) < 0.001f)
  {
    //fs_scale is very close to one, so we can use use the prime index used for 44.1kHz
    return index;
  }
  //EX: If index is 400 (start_index + mult * n) and fs_scale is 2, the target prime index should be ~720
  double topa = sqrt((double)n) * fs_scale * fs_scale;
  double bottoma = log(4 * fs_scale) / log(8.f);
  double a = topa / bottoma;
  int scaled_index = index * fs_scale - a;
  return scaled_index;
}

void FDN::updateDelayLineSizes()
{
  for (int i = 0; i < FDN_SIZE; i++)
  {
    delay_lines[i]->resize(primes[getPrimeIndex(i)]);
  }
}

FDN::~FDN()
{

}

}