#pragma once

#include "visage/app.h"
#include "../Theme.h"
#include "visage_widgets/graph_line.h"
#include "../PlugState.h"
#include "visage_widgets/shader_quad.h"




class ViewBall : public visage::Frame
{
public:
  ViewBall(const PlugState& p);
  void draw(visage::Canvas& canvas) override;
  void resized() override;
  void setFreqData(float* data, size_t size)
  {
    freq_data = data;
    freq_data_size = size;
  }


private:
  std::unique_ptr<visage::GraphLine> visualizer;
  visage::Palette palette;
  visage::BloomPostEffect bloom;
  float* freq_data;
  size_t freq_data_size;
  float* freq_display;
  size_t freq_display_size;
  visage::Shader background_shader;
  PlugState plug_state;

  void fftLinearToLog(const float* linearBins, std::size_t N, float sampleRate, float minFreq, float maxFreq, float minDb);
};