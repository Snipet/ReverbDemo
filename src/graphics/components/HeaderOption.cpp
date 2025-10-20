#include "HeaderOption.h"
#include "assets/fonts/fonts.h"
#include "visage_ui/popup_menu.h"
#include "visage_graphics/theme.h"


HeaderOption::HeaderOption(std::string name, visage::PopupMenu menu)
  : name(name)
  , menu(menu)
{
  mouse_over = false;
}

HeaderOption::~HeaderOption() {

}

void HeaderOption::draw(visage::Canvas& canvas)
{
  if (mouse_over)
  {
    canvas.setColor(0x44ffffff);
    canvas.rectangle(0, 0, width(), height());
  }
  canvas.setColor(0xffffffff);
  canvas.text(name, visage::Font(height() * 0.7, resources::fonts::montserrat_regular), visage::Font::kCenter, 0, 0, width(), height());
}

void HeaderOption::mouseDown(const visage::MouseEvent& e) { showMenu(); }

void HeaderOption::mouseEnter(const visage::MouseEvent& e)
{
  mouse_over = true;
  redraw();
}

void HeaderOption::mouseExit(const visage::MouseEvent& e)
{
  mouse_over = false;
  redraw();
}

void HeaderOption::showMenu() {
  std::unique_ptr<visage::PopupMenuFrame> frame = std::make_unique<visage::PopupMenuFrame>(menu);
  visage::PopupMenuFrame* frame_ptr = frame.get();
  frame_ptr->show(std::move(frame), this, menu_point);
}

void HeaderOption::resized() { menu_point = visage::Point(positionInWindow().x, positionInWindow().y + height()); }