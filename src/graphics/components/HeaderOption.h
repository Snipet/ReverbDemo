#pragma once
#include "visage/ui.h"

class HeaderOption : public visage::Frame {
public:
  HeaderOption(std::string name, visage::PopupMenu menu);
  ~HeaderOption();
  void draw(visage::Canvas& canvas) override;
  void mouseDown(const visage::MouseEvent& e) override;
  void mouseEnter(const visage::MouseEvent& e) override;
  void mouseExit(const visage::MouseEvent& e) override;
  void resized() override;
  void showMenu();

private:
  visage::PopupMenu menu;
  std::string name;
  bool mouse_over;
  visage::Point menu_point;
};