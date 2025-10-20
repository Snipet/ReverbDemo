#pragma once

class Color
{
public:
  Color();
  Color(unsigned int hex);
  Color(unsigned int alpha, unsigned int red, unsigned int green, unsigned int blue);
  ~Color();

  unsigned int a;
  unsigned int r;
  unsigned int g;
  unsigned int b;

  int getHex() { return (a << 24) | (r << 16) | (g << 8) | b; }

  //Set based off a integer hex value
  void set(unsigned int hex);

  //Set based off individual values
  void set(unsigned int alpha, unsigned int red, unsigned int green, unsigned int blue);


  
};