#include "Color.h"

Color::Color() {}

Color::~Color() {}

Color::Color(unsigned int hex) { set(hex); }

Color::Color(unsigned int alpha, unsigned int red, unsigned int green, unsigned int blue) { set(alpha, red, green, blue); }

void Color::set(unsigned int hex)
{
  a = (hex >> 24) & 0xFF;
  r = (hex >> 16) & 0xFF;
  g = (hex >> 8) & 0xFF;
  b = hex & 0xFF;
}

void Color::set(unsigned int alpha, unsigned int red, unsigned int green, unsigned int blue)
{
  a = alpha;
  r = red;
  g = green;
  b = blue;
}

