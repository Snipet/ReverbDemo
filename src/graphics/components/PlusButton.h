#pragma once
#include "visage/ui.h"

class PlusButton : public visage::Frame
{
public:
  PlusButton();
  ~PlusButton();
  void draw(visage::Canvas& canvas) override;
  void mouseEnter(const visage::MouseEvent& e) override;
  void mouseExit(const visage::MouseEvent& e) override;

private:
  visage::Animation<float> size_animation;
};