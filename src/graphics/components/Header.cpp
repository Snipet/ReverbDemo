#include "Header.h"
#include "visage_ui/popup_menu.h"

using namespace visage::dimension;

void Header::draw(visage::Canvas& canvas) {
  //canvas.setColor(0xffff0000);
  //canvas.rectangle(0.f, 0.f, this->width(), this->height());
}

Header::Header(const PlugState& state)
{
  plug_state = state;
  layout().setFlex(true);
  layout().setFlexRows(false);
  preset_bar = std::make_unique<PresetBar>(plug_state);
  leftFrame = std::make_unique<visage::Frame>();
  leftFrame->onDraw() = [f = leftFrame.get()](visage::Canvas& canvas) {
    canvas.setColor(0xff00ff00);
    //canvas.rectangle(0, 0, f->width(), f->height());
  };

  rightFrame = std::make_unique<visage::Frame>();
  rightFrame->onDraw() = [f = rightFrame.get()](visage::Canvas& canvas) {
    canvas.setColor(0xff00ff00);
    //canvas.rectangle(0, 0, f->width(), f->height());
  };

  addChild(leftFrame.get());
  addChild(preset_bar.get());
  addChild(rightFrame.get());
  leftFrame->layout().setFlexGrow(0.3f);
  rightFrame->layout().setFlexGrow(0.3f);
  preset_bar->layout().setFlexGrow(1.f);
}

void Header::mouseDown(const visage::MouseEvent& e) {

  

  redraw();

}

void Header::resized() { redraw(); }