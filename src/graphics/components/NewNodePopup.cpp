#include "NewNodePopup.h"

NewNodePopup::NewNodePopup() { }

NewNodePopup::~NewNodePopup() {

}

void NewNodePopup::draw(visage::Canvas& canvas)
{
  canvas.setColor(0x77000000);
  canvas.fill(0, 0, width(), height());
}

void NewNodePopup::mouseDown(const visage::MouseEvent& e) { redraw(); }

void NewNodePopup::openMenu(visage::Frame* source) {
  parent = source->topParentFrame();
  //setOnTop(true);
  parent->addChild(this);
  redraw();
}

void NewNodePopup::closeMenu() { parent->removeChild(this); }

void NewNodePopup::resized() { redraw(); }