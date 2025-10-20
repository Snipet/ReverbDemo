#pragma once

namespace FunkDSP
{

template <typename T>
class DelayLine
{
public:

  DelayLine(size_t length, double max_mod_depth);
  DelayLine(double max_mod_depth);
  ~DelayLine();

  T tick(T input);
  T read();
  void write(T input);
  void update();

  void setModDepth(double depth);

  void setModInc(double rate);

  void resize(size_t newSize);
  size_t getLength() { return length; }

private:

  T getValueFromdouble(double pos);

  T* buffer;
  size_t length;
  size_t real_length;
  int index;
  double mod_depth;
  double mod_phase;
  double mod_inc;
  double max_mod_depth; //Used to calculate how many more elements should be in buffer* to avoid accidentally reading the input
  T prev_input;
  T prev_output;
};
} // namespace FunkDSP