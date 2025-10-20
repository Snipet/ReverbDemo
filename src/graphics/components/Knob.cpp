#include "Knob.h"
#include "embedded/shaders.h"
#include "visage_graphics/uniforms.h"
#include "assets/fonts/fonts.h"
#include "../IApp.h"
#include "visage_ui/popup_menu.h"
#include "PluginUI.h"

Knob::Knob(const PlugState& p, int param, const KnobPos& pos)
  : background_shader(resources::shaders::vs_shader_quad, resources::shaders::fs_knob_background2, visage::BlendMode::Alpha)
  , param(param)
  , position(pos)
  , font_size_scale(1.f)
  , decimal_digits(1)
  , font_size_scale_dynamic(0.f)
  , max_num_digits(4)
{
  plug_state = p;
  param_ptr = p.plug->GetParam(param);
  norm_value = 1.f;
  lasty = -1.f;
  ring_animation_time = 40.f; //ms
  ring_thickness = 0.f;
  last_ms = visage::time::milliseconds();
  animating = false;
  //montserrat_font = visage::Font(34, resources::fonts::montserrat_light);
  animation_growing = false;
  norm_value = param_ptr->GetNormalized();
  //value_text = this->param_ptr->GetName();
}

Knob::~Knob() { param_ptr = nullptr; }

void Knob::startAnimation(bool grow) {
  animation_growing = grow;
  last_ms = visage::time::milliseconds();
  ring_thickness = grow ? 0.f : ring_thickness;
  animating = true;
}

float Knob::updateAnimation()
{
  long long ms = visage::time::milliseconds();
  float delta = float(ms - last_ms) / ring_animation_time;
  ring_thickness = animation_growing ? std::min(ring_thickness + delta, 1.f) : std::max(ring_thickness - delta, 0.f);
  last_ms = ms;
  if (ring_thickness >= 1.f && animation_growing)
  {
    animating = false;
  }

  if (ring_thickness == 0.f  && !animation_growing)
  {
    animating = false;
  }

  return ring_thickness;
}

void Knob::mouseDown(const visage::MouseEvent& e) {
  lasty = e.position.y;
  if (e.repeatClickCount() == 2 && e.isLeftButton())
  {
    float paramDefault = param_ptr->GetDefault(true);
    norm_value = paramDefault;
    plug_state.plug->SetParameterValue(param, paramDefault);
  }

  if (e.isRightButton())
  {
    visage::PopupMenu menu;
    menu.addOption(0, "Reset to Default");
    menu.addOption(1, "Learn MIDI");
    menu.show(this->topParentFrame(), e.window_position);
  }

}

void Knob::mouseEnter(const visage::MouseEvent& e) {
  startAnimation(true);
}

void Knob::mouseExit(const visage::MouseEvent& e) { startAnimation(false); }




void Knob::mouseDrag(const visage::MouseEvent& e) {
  if (lasty == -1.f)
  {
    lasty = e.position.y;
  }
  float dy = lasty - e.position.y;
  norm_value = norm_value += dy * (e.isCtrlDown() ? 0.002 : 0.008);
  norm_value = std::min(norm_value, 1.f);
  norm_value = std::max(norm_value, 0.f);
  lasty = e.position.y;
  //param_ptr->SetNormalized(norm_value);
  plug_state.plug->SetParameterValue(param, norm_value);
  redraw();
}

void Knob::draw(visage::Canvas& canvas) {
  //canvas.setColor(0xffff00ff);
  //canvas.fill(0.f, 0.f, width(), height());
  //canvas.flatArc(0.f, 0.f, width(), 4.f, 0.f, 2.f);
  float rad = 2.7;
  float rad_amount = 2.7 * norm_value;
  float center = -1.57079632679f;
  float min_amount = center - rad;
  float centerx = width() / 2.f;
  float centery = height() / 2.f;
  float radius = width() * 0.8 * 0.5;
  float circlex = centerx - radius;
  float circley = centery - radius;
  
  float center_amount = norm_value * (center) + (1.f - norm_value) * min_amount;
  
  //canvas.roundedArc(0.f, 0.f, width(), 4.f, center_amount, rad_amount);
  //canvas.circle(circlex, circley, radius * 2.f);
  radius = 30.f;
  float p = rad - norm_value * 2.f * rad;
  p = fmod(p, 3.1415926535f * 2.f);
  float indicatorx = sin(p) * radius + centerx;
  float indicatory = cos(p) * radius + centery;
  float p_norm = p / (3.1415926535f * 2.f);
  unsigned int p_int = static_cast<unsigned int>(norm_value * 255.f);
  float animation_value = updateAnimation();
  unsigned int thickness = static_cast<unsigned int>(animation_value * 255.f);
  unsigned int color_input = p_int;
  color_input = color_input | thickness << 8;
  canvas.setColor(color_input);
  canvas.shader(&background_shader, 0.f, 0.f, width(), height());

  canvas.setColor(0xffffffff);

  float knob_value = param_ptr->GetMin() + param_ptr->GetRange() * param_ptr->GetNormalized();
  value_text = visage::String(knob_value, decimal_digits);
  value_text += param_ptr->GetCustomUnit();

  float dynamic_scaling = 1.f - font_size_scale_dynamic * ((float)value_text.length() / (float)max_num_digits);


  float base_font_size = width() * 0.15;
  canvas.text(value_text, visage::Font((base_font_size + animation_value * base_font_size * 0.2) * dynamic_scaling * font_size_scale, resources::fonts::montserrat_light), visage::Font::kCenter, 0.f, 0.f, width(), height());
  redraw();
  
}

void Knob::resized() {  }

void Knob::setDynamicFontScaling(int maxchars, float amount)
{
  max_num_digits = maxchars;
  font_size_scale_dynamic = amount;
}