#pragma once
#include "visage/windowing.h"
#include "visage/graphics.h"
#include "visage/app.h"
#include "Theme.h"
#include "components/Header.h"
#include "components/ViewBall.h"
#include "components/PluginUI.h"
#include "PlugState.h"
#include "IGraphics_include_in_plug_hdr.h"


class IApp
{
public:
  IApp(iplug::Plugin* plug);
  ~IApp();
  void* OpenWindow(void* pParent, int width, int height);
  void CloseWindow();
  void Resize(int width, int height);
  void SetScale(float scale);
  void SetFreqData(float* data, size_t size)
  {
    freq_data = data;
    freq_data_size = size;
    pluginui->setFreqData(data, size);
  }
  void SetPlug(iplug::Plugin* plug) { plug_state.plug = plug; }
  iplug::Plugin* GetPlug() { return plug_state.plug; }

private:
  std::unique_ptr<visage::ApplicationWindow> app_;
  std::unique_ptr<visage::Window> window_;
  //std::unique_ptr<visage::ApplicationEditor> app_;
  std::unique_ptr<Theme> theme_;
  std::unique_ptr<Header> header_;
  std::unique_ptr<PluginUI> pluginui;
  float* freq_data;
  size_t freq_data_size;
  PlugState plug_state;
  visage::Palette palette;
};