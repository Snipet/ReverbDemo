#pragma once
#include "../PlugState.h"

class PresetBar : public visage::Frame
{
public:
  PresetBar(const PlugState& state);
  void draw(visage::Canvas& canvas) override;

private:
  std::unique_ptr<visage::Frame> text_bar;
  std::unique_ptr<visage::Frame> back_preset;
  std::unique_ptr<visage::Frame> forward_preset;
  PlugState plug_state;
};