#include "PopupMenu.h"

PopupMenu::PopupMenu(const PlugState& state)
{ plug_state = state; }

PopupMenu::~PopupMenu()
{

}

void PopupMenu::draw(visage::Canvas& canvas) {
  canvas.setColor(0xffeeeeee);
  float border_width = 1.f;
  canvas.roundedRectangle(menu_bounds.x() - border_width, menu_bounds.y() - border_width, menu_bounds.width() + border_width * 2.f, menu_bounds.height() + border_width * 2.f, 4.f);
  canvas.setColor(0xff333333);
  canvas.roundedRectangle(menu_bounds.x(), menu_bounds.y(), menu_bounds.width(), menu_bounds.height(), 4.f);
}

void PopupMenu::mouseDown(const visage::MouseEvent& e) {

}

void PopupMenu::show(const visage::Point& p) {
  menu_bounds = visage::Bounds(p.x, p.y, width() * 0.3, height() * 0.3);
}