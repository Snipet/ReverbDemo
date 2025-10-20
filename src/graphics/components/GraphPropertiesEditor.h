#pragma once
#include "visage/ui.h"
#include "ObjectGraphEditor.h"
#include "visage_widgets/color_picker.h"
#include "visage_widgets/text_editor.h"
#include "NodeIOList.h"

enum class ENodePropertyType
{
  kString,
  kFloat,
  kInt,
  kNotSet
};


class NodePropertyFrame : public visage::Frame
{
public:
  NodePropertyFrame(std::string id, const visage::Font& label_font, const visage::Font& editor_font);
  ~NodePropertyFrame();
  void draw(visage::Canvas& canvas) override;
  auto& onUserChange() { return enterkey_callback; }
  void notifyUserMadeChange();
  void setType(ENodePropertyType type);

  //Sets the value in the visage widget
  void setValue(std ::string val);

private:
  std::string id; //Label as well
  std::unique_ptr<visage::TextEditor> text_editor;
  visage::Font label_font;
  visage::Font editor_font;
  std::unique_ptr<visage::Text> label_text;
  ENodePropertyType type;
  visage::CallbackList<void(std::string)> enterkey_callback;
};

class GraphPropertiesEditor : public visage::ScrollableFrame {
public:
  GraphPropertiesEditor(ObjectGraphEditor* graph_editor);
  ~GraphPropertiesEditor();

  void draw(visage::Canvas& canvas) override;
  void resized() override;

private:
  ObjectGraphEditor* graph_editor;
  std::unique_ptr <visage::ColorPicker> color_picker;
  std::unique_ptr <visage::Frame> color_picker_container;
  std::unique_ptr<visage::Frame> node_properties_container;
  float padding;
  std::vector<visage::Frame*> sections;
  std::vector<NodePropertyFrame*> property_editors;
  visage::Font text_editor_font;
  visage::Font property_label_font;

  std::unique_ptr<NodePropertyFrame> name_property;

  std::unique_ptr<NodeIOList> node_io_list;
};