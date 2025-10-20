#pragma once

#include "visage/app.h"
#include "PresetBar.h"

class Header : public visage::Frame
{
public:
  Header(const PlugState& state);
  void draw(visage::Canvas& canvas) override;
  void resized() override;
  void mouseDown(const visage::MouseEvent& e);


private:
  std::unique_ptr<PresetBar> preset_bar;
  std::unique_ptr<visage::Frame> leftFrame;
  std::unique_ptr<visage::Frame> rightFrame;
  PlugState plug_state;
};