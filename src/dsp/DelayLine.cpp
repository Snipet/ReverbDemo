#include "DelayLine.h"
#include <cmath>
#include <memory>

#define M_PI 3.1415926535897
namespace FunkDSP
{

template <typename T>
DelayLine<T>::DelayLine(size_t length, double max_mod_depth)
  : length(0)
  , max_mod_depth(max_mod_depth)
  , index(0)
  , mod_inc(1.f/44100.f)
  , mod_depth(0.f)
  , mod_phase(0.f)
  , buffer(nullptr)
  , prev_input(T(0))
  , prev_output(T(0))
{
  resize(length);
  mod_phase = (double)rand() / (double)RAND_MAX;
}

template <typename T>
DelayLine<T>::DelayLine(double max_mod_depth)
  : length(0)
  , max_mod_depth(max_mod_depth)
  , index(0)
  , mod_inc(1.f / 44100.f)
  , mod_depth(0.f)
  , mod_phase(0.f)
  , buffer(nullptr)
  , real_length(0)
  , prev_input(T(0))
  , prev_output(T(0))
{
  mod_phase = (double)rand() / (double)RAND_MAX;
}


template <typename T>
DelayLine<T>::~DelayLine()
{
  delete[] buffer;
}

template <typename T>
T DelayLine<T>::read()
{
  double mod = std::sin(2 * M_PI * mod_phase) * mod_depth;
  double read_index = static_cast<double>(index) + mod;
  return getValueFromdouble(read_index);
}

template <typename T>
void DelayLine<T>::write(T input)
{
  int write_index = (index + length) % real_length;
  buffer[write_index] = input;
}

template <typename T>
void DelayLine<T>::update()
{
  index = (index + 1) % real_length;
  mod_phase = std::fmod(mod_phase + mod_inc, 1.f);
}

template <typename T>
T DelayLine<T>::tick(T input) {
  T output = read();
  write(input);
  update();
  return output;
}

//template <typename T>
//T DelayLine<T>::getValueFromdouble(double pos)
//{
//  pos = std::fmod(pos, static_cast<double>(real_length)); // Ensure pos is wrapped in range (0 -> real_length)
//  while (pos < 0)
//  {
//    pos += real_length;
//  }
//  size_t lower = static_cast<size_t>(pos);
//  size_t upper = (lower + 1) % real_length;
//  double alpha = pos - static_cast<double>(lower);
//  double a = (1.0f - alpha) / (1.0f + alpha);
//  T x0 = buffer[lower];
//  T x1 = buffer[upper];
//  T output = a * (x0 - prev_output) + x1;
//  prev_input = x0;
//  prev_output = output;
//  return output;
//
//}


template <typename T>
T DelayLine<T>::getValueFromdouble(double pos)
{
  pos = std::fmod(pos, static_cast<double>(real_length)); // Ensure pos is wrapped in range (0 -> real_length)
  while (pos < 0)
  {
    pos += real_length;
  }
  int i = static_cast<int>(std::floor(pos));
  float alpha = pos - i;

  // Wrap indices
  int i0 = (i - 1 + real_length) % real_length;
  int i1 = (i + real_length) % real_length;
  int i2 = (i + 1) % real_length;
  int i3 = (i + 2) % real_length;

  // Read samples
  T x0 = buffer[i0];
  T x1 = buffer[i1];
  T x2 = buffer[i2];
  T x3 = buffer[i3];

  // Compute coefficients
  float a = alpha;
  float h0 = -a * (a - 1.0f) * (a - 2.0f) / 6.0f;
  float h1 = (a + 1.0f) * (a - 1.0f) * (a - 2.0f) / 2.0f;
  float h2 = -(a + 1.0f) * a * (a - 2.0f) / 2.0f;
  float h3 = (a + 1.0f) * a * (a - 1.0f) / 6.0f;

  // Interpolate
  return x0 * h0 + x1 * h1 + x2 * h2 + x3 * h3;
}

template <typename T>
void DelayLine<T>::resize(size_t size)
{
  length = size;
  real_length = size + std::ceil(max_mod_depth); //How much to allocate
  T* new_buffer = new T[real_length];
  for (int i = 0; i < real_length; i++)
  {
    new_buffer[i] = T(0);
  }
  if (buffer != nullptr)
  {
    delete[] buffer;
  }
  buffer = new_buffer;
  for (int i = 0; i < real_length; i++)
  {
    buffer[i] = T(0);
  }
  index = std::min(index, (int)real_length); //Ensure index does not go out of bounds
}

template <typename T>
void DelayLine<T>::setModDepth(double depth)
{
  this->mod_depth = depth;
}

template <typename T>
void DelayLine<T>::setModInc(double inc)
{
  this->mod_inc = inc;
}


template class DelayLine<double>;
template class DelayLine<double>;

} // namespace FunkDSP

