#pragma once
#include "Color.h"

class Theme
{
public:
  Theme();
  ~Theme();
  void createDefault();
  Color getBackgroundColor() { return background; }
  Color getBackground2Color() { return background2; }
  Color getViewport1Color() { return viewport1; }

private:
  Color background;
  Color background2;
  Color viewport1;

};