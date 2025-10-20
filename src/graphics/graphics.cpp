#include "graphics.h"
#include <iostream>

void IVWindow::init() {
  ballx = 0;
  bally = 0;
}

void IVWindow::draw(visage::Canvas& canvas)
{
  canvas.setColor(0xff000066);
  canvas.fill(0, 0, this->width(), this->height());

  float circle_radius = this->height() * 0.01f;
  //float x = this->width() * 0.5f - circle_radius;
  //float y = this->height() * 0.5f - circle_radius;
  canvas.setColor(0xff00ffff);
  canvas.circle(ballx, bally, 2.0f * circle_radius);
  
}

void IVWindow::mouseDown(const visage::MouseEvent& e)
{
  ballx = 300;
  bally = 300;
}
