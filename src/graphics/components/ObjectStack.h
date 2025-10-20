#pragma once

#include "visage_ui/frame.h"
#include "visage_ui/scroll_bar.h"
#include "../PlugState.h"
#include "PlusButton.h"
#include "MasterEffect.h"


class ObjectStack : public visage::Frame
{
public:
  ObjectStack(const PlugState& p);
  ~ObjectStack();
  void draw(visage::Canvas& canvas) override;
  void mouseEnter(const visage::MouseEvent& e) override;
  void mouseExit(const visage::MouseEvent& e) override;
  void recalculateObjects();

private:
  PlugState plug_state;
  std::unique_ptr<PlusButton> plus_button;
  std::unique_ptr<visage::Frame> header;
  visage::Palette palette;
  std::vector<std::unique_ptr<MasterEffect>> objects;
};
