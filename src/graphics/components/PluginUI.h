#pragma once

#include "visage/app.h"
#include "ViewBall.h"
#include "../Theme.h"
#include "../PlugState.h"
#include "Knob.h"
#include "MainEditor.h"
#include "ObjectStack.h"
#include "ObjectEditor.h"

class PluginUI : public visage::Frame
{
public:
  PluginUI(const PlugState& p);
  ~PluginUI();
  void draw(visage::Canvas& canvas) override;
  void resized() override;
  void showObjectEditor(DSPObject* object);


  void setFreqData(float* data, size_t size)
  {
    //freq_data = data;
    //freq_data_size = size;
    main_editor->setFreqData(data, size);
  }


private:
  ObjectStack* object_stack;
  MainEditor* main_editor;
  ObjectEditor* object_editor;
  PlugState plug_state;
};