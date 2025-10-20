#pragma once

#include "../PlugState.h"
#include "../Theme.h"
#include "Knob.h"
#include "ViewBall.h"
#include "visage/app.h"

struct UIKnob
{
  std::unique_ptr<Knob> knob;
  std::unique_ptr<visage::Frame> parent;
  std::unique_ptr<visage::Frame> text_label;
};

class MainEditor : public visage::Frame
{
public:
  MainEditor(const PlugState& p);
  ~MainEditor();
  void draw(visage::Canvas& canvas) override;
  void resized() override;
  void mouseDown(const visage::MouseEvent& e);
  Knob* addKnob(int param, float xnorm, float ynorm, float sizenorm);
  Knob* getKnobByParam(int param);
  void setKnobBounds();

  void setFreqData(float* data, size_t size)
  {
    freq_data = data;
    freq_data_size = size;
    view_ball->setFreqData(data, size);
  }


private:
  unsigned int color;
  bool state;
  std::unique_ptr<ViewBall> view_ball;
  float* freq_data;
  size_t freq_data_size;
  std::vector<UIKnob> knobs;
  std::unique_ptr<visage::Frame> main_knobs_frame;
  visage::Font tmpFont;
  PlugState plug_state;
};