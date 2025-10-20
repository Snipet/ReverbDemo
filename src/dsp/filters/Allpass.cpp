#include "Allpass.h"

namespace FunkDSP
{
AllpassFilter::AllpassFilter(size_t max_length)
  : max_length(max_length)
  , a(0.f)
  , delay_line(nullptr)
  , length(max_length)
  , index(0)
{
  resize(max_length);
}

AllpassFilter::AllpassFilter(size_t max_length, float a)
  : max_length(max_length)
  , a(a)
  , delay_line(nullptr)
  , length(max_length)
  , index(0)
{
  resize(max_length);
}

AllpassFilter::~AllpassFilter()
{
  if (delay_line != nullptr)
  {
    delete delay_line;
  }
}

float AllpassFilter::tick(float input) {
  float delayed_sample = delay_line[index];
  float output = -a * input + delayed_sample;
  delay_line[index] = input + a * delayed_sample;
  index = (index + 1) % length;
  return output;
}

void AllpassFilter::setA(float newA) { this->a = newA; }
void AllpassFilter::setLength(size_t newLength) {
  this->length = std::min(newLength, max_length);
}

void AllpassFilter::resize(size_t newMaxLength) {
  float* newBuffer = new float[newMaxLength];
  for (int i = 0; i < newMaxLength; i++)
  {
    newBuffer[i] = 0.f;
  }

  if (delay_line != nullptr)
  {
    delete[] delay_line;
  }

  delay_line = newBuffer;
  max_length = newMaxLength;
  length = std::min(length, max_length);
}
} // namespace FunkDSP