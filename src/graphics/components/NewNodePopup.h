#pragma once

#include "visage/ui.h"

class NewNodePopup : public visage::Frame {
public:
  NewNodePopup();
  ~NewNodePopup();

  void draw(visage::Canvas& canvas) override;

  void openMenu(visage::Frame* source);
  void closeMenu();
  void resized() override;
  void mouseDown(const visage::MouseEvent& e) override;

private:
  visage::Frame* parent;
};