#pragma once
#include "../PlugState.h"
#include "visage_widgets/shader_quad.h"

struct KnobPos
{
  float xnorm;
  float ynorm;
  float sizenorm;
  KnobPos(float xnorm, float ynorm, float sizenorm)
    : xnorm(xnorm)
    , ynorm(ynorm)
    , sizenorm(sizenorm)
  {
  }
};

class Knob : public visage::Frame
{
public:
  Knob(const PlugState& p, int param, const KnobPos& pos);
  ~Knob();
  void draw(visage::Canvas& canvas) override;
  void resized() override;
  void mouseDrag(const visage::MouseEvent& e) override;
  void mouseDown(const visage::MouseEvent& e) override;
  void mouseEnter(const visage::MouseEvent& e) override;
  void mouseExit(const visage::MouseEvent& e) override;
  void startAnimation(bool grow);
  float updateAnimation();
  inline int getParam() { return param; }
  inline KnobPos getPosition() { return position; }
  visage::String getKnobName() { return visage::String(param_ptr->GetName()); }
  void setFontSizeScale(float scale) { font_size_scale = scale; }
  void setNumDecimalDigits(int num) { decimal_digits = num; }
  void setDynamicFontScaling(int maxchars, float amount = 0.2f);

private:
  float norm_value; //[0, 1]
  float lasty;
  visage::Shader background_shader;
  float ring_thickness;
  long long last_ms;
  float ring_animation_time;
  bool animating;
  bool animation_growing;
  visage::Font montserrat_font;
  visage::String value_text;
  iplug::IParam* param_ptr;
  int param;
  KnobPos position; //Position relative to the parent
  float font_size_scale;
  int decimal_digits;
  int max_num_digits;
  float font_size_scale_dynamic;
  PlugState plug_state;
};