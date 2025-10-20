#include "ObjectStack.h"

using namespace visage::dimension;



ObjectStack::ObjectStack(const PlugState& p) {
  plug_state = p;
  plus_button = std::make_unique<PlusButton>();

  layout().setPadding(2_vmin);
  layout().setFlex(true);
  layout().setFlexRows(true);


  header = std::make_unique<visage::Frame>();
  header->onDraw() = [f = header.get()](visage::Canvas& canvas) {
    //canvas.setColor(0xffff0000);
    //canvas.rectangle(0, 0, f->width(), f->height());
  };

  plus_button->setPalette(&palette);

  plus_button->onMouseDown() = [f = plus_button.get()](const visage::MouseEvent& e) {
    visage::PopupMenu menu;
    visage::PopupMenu reverbMenu("Reverb");
    reverbMenu.addOption(0, "Blah");

    visage::PopupMenu delayMenu("Delay");
    delayMenu.addOption(1, "Blah");

    visage::PopupMenu distortionMenu("Distortion");
    distortionMenu.addOption(2, "Blah");

    menu.addOption(3, "New");

    menu.addSubMenu(reverbMenu);
    menu.addSubMenu(delayMenu);
    menu.addSubMenu(distortionMenu);

    visage::Point point = visage::Point(f->positionInWindow().x + f->width() / 2.f, f->positionInWindow().y + f->height());
    menu.show(f, point);
  };

  objects.push_back(std::make_unique<MasterEffect>(plug_state, "Example"));

  objects[0]->initDefaultGraph();
  recalculateObjects();

}

void ObjectStack::recalculateObjects() {
  removeAllChildren();
  header->layout().setHeight(10_vmin);
  header->layout().setMarginTop(5_vmin);
  header->layout().setMarginLeft(5_vmin);
  header->layout().setMarginRight(5_vmin);
  header->layout().setFlex(true);
  plus_button->layout().setFlexGrow(1.f);
  addChild(header.get());
  header->addChild(plus_button.get());
  for (auto& object : objects)
  {
    object->layout().setHeight(10_vmin);
    object->layout().setMarginTop(1_vmin);
    addChild(object.get());
  }
}

ObjectStack::~ObjectStack()
{
}

void ObjectStack::mouseEnter(const visage::MouseEvent& e) {

}

void ObjectStack::mouseExit(const visage::MouseEvent& e) {

}

void ObjectStack::draw(visage::Canvas& canvas) {
  canvas.setColor(0xffdddddd);
  canvas.roundedRectangle(0, 0, width(), height(), 30.f);
}