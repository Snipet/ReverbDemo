#pragma once
#include "../PlugFrame.h"

class PopupMenu : public visage::Frame
{
public:
  PopupMenu(const PlugState& state);
  ~PopupMenu();
  void draw(visage::Canvas& canvas) override;
  void mouseDown(const visage::MouseEvent& e) override;
  void show(const visage::Point& point);

private:
  visage::Bounds menu_bounds;
  PlugState plug_state;
};