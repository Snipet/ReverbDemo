#pragma once
#include "visage/app.h"
#include "../PlugState.h"
#include "DSPObject.h"
#include "HeaderOption.h"
#include "ObjectGraphEditor.h"
#include "GraphPropertiesEditor.h"
#include "NewNodePopup.h"

enum class EDropdownFileOptions
{
  kNew,
  kOpen,
  kSave,
  kSaveAs
};

enum class EDropdownViewOptions
{
  kToggleDebug
};

class ObjectEditor : public visage::ApplicationWindow
{
public:
  ObjectEditor(const PlugState& state);
  ~ObjectEditor();

  void draw(visage::Canvas& canvas) override;
  void changeObject(DSPObject* obj);
  void resized() override;

private:
  PlugState plug_state;
  DSPObject* current_object;
  std::unique_ptr <visage::Frame> header;
  std::unique_ptr<ObjectGraphEditor> graph_editor;
  std::unique_ptr<GraphPropertiesEditor> properties_editor;
  std::unique_ptr<visage::Frame> editors_container;
  visage::Palette palette_;
  std::unique_ptr<HeaderOption> fileOption;
  std::unique_ptr<HeaderOption> viewOption;
};