#include "GraphPropertiesEditor.h"
#include "assets/fonts/fonts.h"

using namespace visage::dimension;

bool isValidIdentifier(const std::string& s)
{
  if (s.empty() || !std::isalpha(static_cast<unsigned char>(s[0])))
    return false;

  for (char c : s)
  {
    if (!std::isalnum(static_cast<unsigned char>(c)))
      return false;
  }

  return true;
}

NodePropertyFrame::NodePropertyFrame(std::string id, const visage::Font& label_font, const visage::Font& editor_font)
  : id(id)
  , label_font(label_font)
  , editor_font(editor_font)
{
  layout().setWidth(100_vw);
  layout().setHeight(visage::Dimension::logicalPixels(label_font.size() * 1.7));
  layout().setFlex(true);
  layout().setFlexRows(false);
  text_editor = std::make_unique<visage::TextEditor>();
  text_editor->setJustification(visage::Font::kLeft);
  text_editor->layout().setWidth(50_vw);
  text_editor->layout().setHeight(100_vh);
  text_editor->layout().setMarginLeft(50_vw);
  text_editor->setFont(editor_font);
  type = ENodePropertyType::kNotSet;
  addChild(text_editor.get());

  text_editor->onEnterKey() = [&]() { notifyUserMadeChange(); };

  label_text = std::make_unique<visage::Text>(id, label_font, visage::Font::kLeft);
}

NodePropertyFrame::~NodePropertyFrame() {

}

void NodePropertyFrame::setType(ENodePropertyType newType) { type = newType; }

void NodePropertyFrame::draw(visage::Canvas& canvas)
{
  canvas.setColor(0xff222222);
  canvas.text(label_text.get(), 0, 0, width(), height());
}

void NodePropertyFrame::notifyUserMadeChange()
{
  std::string result = "";
  switch (type)
  {
  case ENodePropertyType::kString:
  case ENodePropertyType::kFloat:
  case ENodePropertyType::kInt:
    result = visage::String::convertToUtf8(text_editor->text().c_str());
    break;
  }

  enterkey_callback.callback(result);
}

void NodePropertyFrame::setValue(std::string value) {
  switch (type)
  {
  case ENodePropertyType::kString:
  case ENodePropertyType::kFloat:
  case ENodePropertyType::kInt:
    text_editor->setText(value);
    break;
  }
}

//=================================================================================


GraphPropertiesEditor::GraphPropertiesEditor(ObjectGraphEditor* ge)
  : graph_editor(ge)
{
  padding = 5.f;

  text_editor_font = visage::Font(14, resources::fonts::montserrat_regular);
  property_label_font = visage::Font(14, resources::fonts::montserrat_bold);

  color_picker = std::make_unique<visage::ColorPicker>();
  color_picker->onColorChange() = [g = graph_editor](const visage::Color& color) {
    if (g->getSelectedNode())
    {
      g->getSelectedNode()->color = color;
      g->redraw();
    }
  };

  color_picker_container = std::make_unique<visage::Frame>();
  color_picker_container->onDraw() = [f = color_picker_container.get()](visage::Canvas& canvas) {
    canvas.setColor(0xfffafafa);
    canvas.roundedRectangle(0, 0, f->width(), f->height(), 12.f);
  };


  node_properties_container = std::make_unique<visage::Frame>();
  node_properties_container->onDraw() = [f = node_properties_container.get()](visage::Canvas& canvas) {
    //canvas.setColor(0xffcccccc);
    //canvas.roundedRectangle(0, 0, f->width(), f->height(), 12.f);
  };

  //color_picker->layout().setDimensions(100_vw, 100_vh);

  color_picker_container->layout().setFlexGrow(1.f);
  color_picker_container->layout().setWidth(100_vw);
  color_picker_container->layout().setHeight(100_vw);
  color_picker_container->layout().setFlex(true);
  color_picker_container->layout().setPadding(visage::Dimension::logicalPixels(padding * 2.f));
  color_picker->layout().setFlexGrow(1.f);
  color_picker_container->addChild(color_picker.get());

  node_properties_container->layout().setFlexGrow(1.f);
  node_properties_container->layout().setWidth(100_vw);
  node_properties_container->layout().setHeight(100_px);
  node_properties_container->layout().setFlex(true);
  node_properties_container->layout().setFlexRows(true);

  name_property = std::make_unique<NodePropertyFrame>("Name", property_label_font, text_editor_font);
  name_property->setType(ENodePropertyType::kString);
  name_property->onUserChange() = [g = graph_editor](std::string str) { //Callback for when user changes the text field
    if (g->getSelectedNode() && isValidIdentifier(str))
    {
      g->renameNode(g->getSelectedNode()->id, str);
    }
  };
  property_editors.push_back(name_property.get());

  for (auto& propertyFrame : property_editors)
  {
    node_properties_container->addChild(propertyFrame);
  }


  this->scrollableLayout().setFlex(true);
  this->scrollableLayout().setFlexRows(false);
  this->scrollableLayout().setFlexWrap(true);
  this->scrollableLayout().setPadding(visage::Dimension::logicalPixels(padding));
  //color_picker->layout().setFlexGrow(1.f);
  sections.push_back(color_picker_container.get());
  sections.push_back(node_properties_container.get());

  node_io_list = std::make_unique<NodeIOList>(true);
  node_io_list->layout().setWidth(100_vw);
  //node_io_list->layout().setHeight(visage::Dimension::logicalPixels(100));

  sections.push_back(node_io_list.get());

  graph_editor->onNewNodeSelection() = [&](DSPNode* node) {
    if (node)
    {
      color_picker->setColor(node->color);
      name_property->setValue(node->id);
    }
    else
    {
      name_property->setValue("");
    }
    node_io_list->setCurrentNode(node);
    node_io_list->resized();
    //computeLayout(node_io_list.get());
    redraw();
    this->scrollDown(); //This seems to be the only way to make NodeIOList's height reset properly
    this->scrollUp();
    node_io_list->redraw();
  };

  for (auto& section : sections)
  {
    section->layout().setMarginBottom(5_px);
    addScrolledChild(section);
  }

  node_properties_container->layout().setHeight(name_property->layout().height() * property_editors.size());
}

GraphPropertiesEditor::~GraphPropertiesEditor() {

}

void GraphPropertiesEditor::draw(visage::Canvas& canvas)
{
  canvas.setColor(0xffdddddd);
  canvas.fill(0, 0, width(), height());
  //float color_picker_bleed = padding * 0.8;
  //canvas.setColor(0xfffafafa);
  //canvas.roundedRectangle(color_picker->bounds().x() - color_picker_bleed, color_picker->bounds().y() - color_picker_bleed, color_picker->bounds().width() + color_picker_bleed * 2.f,
  //                        color_picker->bounds().height() + color_picker_bleed * 2.f, 16.f);
}

void GraphPropertiesEditor::resized()
{
  ScrollableFrame::resized();
  setScrollableHeight(sections.back()->bottom() + height());
}