#pragma once
#include "visage/ui.h"
#include "IPlug_include_in_plug_hdr.h"

struct PlugState
{
  iplug::Plugin* plug;
  visage::Frame* plug_ui;
};
