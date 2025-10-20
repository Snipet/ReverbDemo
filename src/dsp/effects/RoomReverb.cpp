#include "RoomReverb.h"

// TODO: Add allpass interpolation to replace linear interpolation in the Delay Line
//       Any signal path should use double instead of double

#define NALLPASS 1

namespace FunkDSP
{

RoomReverb::RoomReverb(double sample_rate)
  : sample_rate(sample_rate)
  , num_late_fdns(3)
{
  early_fdn = new FDN(130, 5, 0.45, 11000. * 2.0, sample_rate);
  late_fdns = new FDN*[num_late_fdns];
  signal_vector = new double[FDN_SIZE];
  for (unsigned int i = 0; i < num_late_fdns; i++)
  {
    late_fdns[i] = new FDN(300 + i * 10, 30 + i * 20, 0.94, 8000. * 2., sample_rate);
  }

  for (int i = 0; i < FDN_SIZE; i++)
  {
    signal_vector[i] = 0.f;
  }

  left_allpass = new AllpassFilter*[NALLPASS];
  right_allpass = new AllpassFilter*[NALLPASS];
  for (int i = 0; i < NALLPASS; i++)
  {
    left_allpass[i] = new AllpassFilter(300 + i * 100, 0.3);
    right_allpass[i] = new AllpassFilter(300 + i * 100, 0.3);
  }
}

void RoomReverb::processBlock(double** inputs, double** outputs, int nFrames)
{
  for (int s = 0; s < nFrames; s++)
  {
    double inputL = (double)inputs[0][s];
    double inputR = (double)inputs[1][s];
    for (int i = 0; i < NALLPASS; i++)
    {
      // inputL = left_allpass[i]->tick(inputL);
      // inputR = right_allpass[i]->tick(inputR);
    }
    //!! ASSUMES FDN_SIZE IS 4 !!
    signal_vector[0] = inputL;
    signal_vector[1] = inputR;
    signal_vector[2] = inputL;
    signal_vector[3] = inputR;
    early_fdn->tick(signal_vector);

    // Process late reverb
    double temp[4];
    for (int i = 0; i < 4; i++)
    {
      temp[i] = 0;
    }
    for (int i = 0; i < num_late_fdns; i++)
    {
      late_fdns[i]->tick(signal_vector);
      double* output_values = late_fdns[i]->getReadValues();
      for (int j = 0; j < FDN_SIZE; j++)
      {
        temp[j] += output_values[j];
      }
    }

    // Scale output values
    double scale = 1.f / (double)num_late_fdns;
    for (int i = 0; i < num_late_fdns; i++)
    {
      temp[i] = temp[i] * scale;
    }

    // double outLeft = 0.5 * (signal_vector[0] + signal_vector[3]);
    // double outRight = 0.5 * (signal_vector[1] + signal_vector[2]);
    // double outLeft = early_fdn->getReadValues()[0];
    // double outRight = early_fdn->getReadValues()[1];

    double outLeft = 0.;
    double outRight = 0.;

    double earlyLateMix = 0.5;

    double* earlyOutput = early_fdn->getReadValues();
    double earlyLeft = earlyOutput[1] + earlyOutput[2];
    double earlyRight = earlyOutput[1] - earlyOutput[2];

    for (int i = 0; i < NALLPASS; i++)
    {
      earlyLeft = left_allpass[i]->tick(earlyLeft);
      earlyRight = right_allpass[i]->tick(earlyRight);
    }

    double lateLeft = temp[1] + temp[2];
    double lateRight = temp[1] - temp[2];

    outLeft = earlyLeft + earlyLateMix * (lateLeft - earlyLeft);
    outRight = earlyRight + earlyLateMix * (lateRight - earlyRight);
    outputs[0][s] = (double)outLeft;
    outputs[1][s] = (double)outRight;
  }
}

void RoomReverb::setSampleRate(double newSampleRate)
{
  if ((int)newSampleRate != (int)sample_rate)
  {
    sample_rate = newSampleRate;
    early_fdn->setSampleRate(sample_rate);
    for (int i = 0; i < num_late_fdns; i++)
    {
      late_fdns[i]->setSampleRate(sample_rate);
    }
  }
}

} // namespace FunkDSP