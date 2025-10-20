#include "MasterEffect.h"
#include "PluginUI.h"
#include "assets/fonts/fonts.h"
#include "assets/svgs/svgs.h"



MasterEffect::MasterEffect(const PlugState& state, std::string name)
{
  this->name = name;
  object = std::make_unique<DSPObject>(state, name);
  params.resize(0);
  expanded = false;
  mouse_over_edit = false;
  plug_state = state;
}

MasterEffect::~MasterEffect()
{

}


void MasterEffect::draw(visage::Canvas& canvas)
{
  canvas.setColor(0xfffefefe);
  canvas.roundedRectangle(0, 0, width(), height(), height() * 0.3);
  canvas.setColor(0xff555555);
  // canvas.roundedRectangleBorder(0, 0, width(), height(), height() * 0.1, 1.f);
  float fontx = 0.02;
  float editbuttonx = width() - height();
  float editbuttonpad = height() * 0.1;
  canvas.text(name, visage::Font(height() * 0.6, resources::fonts::montserrat_bold), visage::Font::kLeft, width() * fontx, 0, width() * (1.f - fontx), height());
  canvas.setColor(mouse_over_edit ? 0xff333333 : 0xff777777);
  canvas.svg(resources::svgs::edit, edit_button_bounds.x(), edit_button_bounds.y(), edit_button_bounds.width(), edit_button_bounds.height(), 0);
}

void MasterEffect::mouseDown(const visage::MouseEvent& e)
{

  if (edit_button_bounds.contains(e.position.x, e.position.y))
  {
    PluginUI* ui = static_cast<PluginUI*>(plug_state.plug_ui);
    if (ui)
    {
      ui->showObjectEditor(object.get());
    }
  }
}

void MasterEffect::mouseEnter(const visage::MouseEvent& e) { checkMouseOver(e); }

void MasterEffect::mouseMove(const visage::MouseEvent& e) { checkMouseOver(e); }

void MasterEffect::mouseExit(const visage::MouseEvent& e) { checkMouseOver(e); }

void MasterEffect::checkMouseOver(const visage::MouseEvent& e)
{
  bool mouseover_tmp = edit_button_bounds.contains(e.position.x, e.position.y);
  if (mouseover_tmp != mouse_over_edit)
  {
    mouse_over_edit = mouseover_tmp;
    this->setCursorStyle(mouse_over_edit ? visage::MouseCursor::Pointing : visage::MouseCursor::Arrow);
    redraw();
  }
}

void MasterEffect::initDefaultGraph() { object->initDefaultGraph(); }

void MasterEffect::resized()
{
  float editbuttonx = width() - height();
  float editbuttonpad = height() * 0.1;
  edit_button_bounds = visage::Bounds(editbuttonx + editbuttonpad, editbuttonpad, height() - editbuttonpad * 2.f, height() - editbuttonpad * 2.f);
}
