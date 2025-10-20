#include "ObjectEditor.h"
#include "assets/fonts/fonts.h"
#include "visage_widgets/graph_line.h"

using namespace visage::dimension;

ObjectEditor::ObjectEditor(const PlugState& state)
  : plug_state(state)
{
  setTitle("Object Editor");
  layout().setFlex(true);
  layout().setFlexRows(true);
  setPalette(&palette_);
  palette()->setColor(visage::theme::ColorId::nameIdMap()["PopupMenuBackground"], 0xffdddddd);
  palette()->setColor(visage::theme::ColorId::nameIdMap()["PopupMenuSelection"], 0xff444444);
  palette()->setColor(visage::theme::ColorId::nameIdMap()["PopupMenuText"], 0xff333333);
  palette()->setColor(visage::theme::ColorId::nameIdMap()["PopupMenuSelectionText"], 0xffeeeeee);

  palette()->setColor(visage::theme::ColorId::nameIdMap()["TextEditorBackground"], 0xfffafafa);
  //palette()->setColor(visage::theme::ColorId::nameIdMap()["TextEditorBorder"], 0xff111111);
  palette()->setColor(visage::theme::ColorId::nameIdMap()["TextEditorText"], 0xff222222);
  palette()->setColor(visage::theme::ColorId::nameIdMap()["TextEditorCaret"], 0xff222222);
  palette()->setColor(visage::theme::ColorId::nameIdMap()["TextEditorSelection"], 0x22222222);
  palette()->setValue(visage::theme::ValueId::nameIdMap()["TextEditorRounding"], 2.f);
  palette()->setColor(visage::GraphLine::LineColor, 0xffffffff);



  header = std::make_unique<visage::Frame>();
  header->layout().setHeight(25_px);
  header->layout().setFlex(true);
  header->layout().setFlexRows(false);
  header->layout().setPadding(1_px);
  //header->layout().setFlexGrow(1.f);
  header->onDraw() = [f = header.get()](visage::Canvas& canvas) {
    canvas.setColor(0xff444444);
    canvas.fill(0, 0, f->width(), f->height());
  };
  addChild(header.get());

  visage::PopupMenu fileOptionMenu;
  fileOptionMenu.addOption((int)EDropdownFileOptions::kNew, "New");
  fileOptionMenu.addOption((int)EDropdownFileOptions::kOpen, "Open");
  fileOptionMenu.addOption((int)EDropdownFileOptions::kSave, "Save");
  fileOptionMenu.addOption((int)EDropdownFileOptions::kSaveAs, "Save As");


  fileOptionMenu.onSelection() = [this](int id) { };

  fileOption = std::make_unique<HeaderOption>("File", fileOptionMenu);

  header->addChild(fileOption.get());
  fileOption->layout().setWidth(50_px);
  fileOption->layout().setHeight(100_vh);


  visage::PopupMenu viewOptionMenu;
  viewOptionMenu.addOption((int)EDropdownViewOptions::kToggleDebug, "Toggle Debug");


  viewOptionMenu.onSelection() = [this](int id) {
    switch ((EDropdownViewOptions)id)
    {
    case EDropdownViewOptions::kToggleDebug:
      graph_editor->toggleDebugText();
      break;
    }
  };

  viewOption = std::make_unique<HeaderOption>("View", viewOptionMenu);

  header->addChild(viewOption.get());
  viewOption->layout().setWidth(50_px);
  viewOption->layout().setHeight(100_vh);



  editors_container = std::make_unique<visage::Frame>();
  editors_container->layout().setFlexGrow(1.f);
  editors_container->layout().setFlex(true);
  editors_container->layout().setFlexRows(false);
  editors_container->onDraw() = [f = editors_container.get()](visage::Canvas& canvas) {
    canvas.setColor(0xffff0000);
    canvas.fill(0, 0, f->width(), f->height());
  };


  graph_editor = std::make_unique<ObjectGraphEditor>(current_object);
  graph_editor->layout().setFlexGrow(1.f);


  properties_editor = std::make_unique<GraphPropertiesEditor>(graph_editor.get());
  properties_editor->layout().setWidth(200_px);

  addChild(editors_container.get());

  editors_container->addChild(graph_editor.get());
  editors_container->addChild(properties_editor.get());


  graph_editor->onCreateNewNode() = [&]() {
  };

}

ObjectEditor::~ObjectEditor()
{
  
}

void ObjectEditor::draw(visage::Canvas& canvas)
{
  canvas.setColor(0xffff0000);
  canvas.fill(0, 0, width(), height());
  //canvas.setColor(0xffffffff);
  //canvas.text(current_object->getName(), visage::Font(30, resources::fonts::montserrat_bold), visage::Font::kCenter, 0, 0, width(), height());
}

void ObjectEditor::changeObject(DSPObject* object) {
  current_object = object;
  if (graph_editor && object)
  {
    graph_editor->setCurrentObject(current_object);
  }
  redraw();
}

void ObjectEditor::resized() {
}