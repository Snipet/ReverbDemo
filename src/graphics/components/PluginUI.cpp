#include "PluginUI.h"
#include "../IApp.h"
#include "Params.h"
#include "assets/fonts/fonts.h"
#include "visage_ui/layout.h"

using namespace visage::dimension;

void PluginUI::draw(visage::Canvas& canvas)
{
  //canvas.setColor(0xff505050);
  //canvas.rectangle(0.f, 0.f, this->width(), this->height());

  //canvas.setColor(0x45000000);
  //canvas.roundedRectangleShadow(0.f, 60.f, this->width(), this->height(), 30.f, 25.f);

  canvas.setColor(0xfff3f3f3);
  canvas.roundedRectangle(0.f, 0.f, this->width(), this->height() * 2.f, 30.f);

}

PluginUI::PluginUI(const PlugState& p)
{
  plug_state = p;
  plug_state.plug_ui = this;
  object_stack = new ObjectStack(plug_state);
  main_editor = new MainEditor(plug_state);
  object_editor = new ObjectEditor(plug_state);

  layout().setFlex(true);
  layout().setFlexRows(false);
  object_stack->layout().setFlexGrow(0.5f);
  main_editor->layout().setFlexGrow(1.f);

  object_stack->layout().setMargin(3_vmin);

  addChild(object_stack);
  addChild(main_editor);



}

PluginUI::~PluginUI()
{
  delete object_editor;
  delete main_editor;
  delete object_stack;
}

void PluginUI::showObjectEditor(DSPObject* object)
{
  if (object)
  {
    object_editor->changeObject(object);
    if (!object_editor->isShowing())
    {
      // Window needs to be opened
      object_editor->show(10_vw, 10_vh, 700_px, 500_px);
    }
  }

  resized();
}

void PluginUI::resized() { redraw(); }