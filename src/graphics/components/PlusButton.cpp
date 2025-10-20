#include "PlusButton.h"

PlusButton::PlusButton() {
  size_animation = visage::Animation<float>(80);
  size_animation.setTargetValue(1.f);
  size_animation.target(true, true);
}

PlusButton::~PlusButton() {

}

void PlusButton::draw(visage::Canvas& canvas) {
  canvas.setColor(0xfffdfdfd);
  float size = height();
  float sizedif = size * 0.02f * size_animation.update();
  canvas.roundedRectangle(sizedif, sizedif, width() - sizedif * 2.f, height() - sizedif * 2.f, size * 0.2);
  float centerx = bounds().xCenter();
  float centery = bounds().yCenter();
  float thickness = size * 0.1;
  canvas.setColor(0xff999999);
  canvas.segment(centerx, sizedif + thickness * 2.f, centerx, height() - sizedif - thickness * 2.f, thickness, true);
  canvas.segment(centerx - size * 0.5 + sizedif + thickness * 2.f, centery, centerx + size * 0.5 - sizedif - thickness * 2.f, centery, thickness, true);
  if (size_animation.isAnimating())
  {
    redraw();
  }
}

void PlusButton::mouseEnter(const visage::MouseEvent& e) {
  size_animation.target(false);
  setCursorStyle(visage::MouseCursor::Pointing);
  redraw();
}

void PlusButton::mouseExit(const visage::MouseEvent& e) {
  size_animation.target(true);
  setCursorStyle(visage::MouseCursor::Arrow);
  redraw();
}