#pragma once

#include "visage/windowing.h"
#include "visage/graphics.h"
#include "visage/app.h"

class IVWindow : public visage::ApplicationWindow
{
public:
  IVWindow()
    : visage::ApplicationWindow()
  {
    ballx = 0;
    bally = 0;
  }

  void init();

  void draw(visage::Canvas& canvas) override;
  void mouseDown(const visage::MouseEvent& e) override;


private:
  int ballx;
  int bally;

};