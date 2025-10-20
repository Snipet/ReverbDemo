#pragma once
#include <algorithm>

namespace FunkDSP
{

class AllpassFilter
{
public:
  AllpassFilter(size_t max_length);
  AllpassFilter(size_t max_length, float a);
  ~AllpassFilter();

  float tick(float input);
  void setA(float newA);
  void setLength(size_t newLength);
  void resize(size_t newMaxSize);


private:
  float* delay_line;
  float a;
  int index;
  size_t max_length;
  size_t length;
};


}