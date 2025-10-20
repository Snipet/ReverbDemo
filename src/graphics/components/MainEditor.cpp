#include "../IApp.h"
#include "Params.h"
#include "MainEditor.h"
#include "assets/fonts/fonts.h"
#include "visage_ui/layout.h"

using namespace visage::dimension;

void MainEditor::draw(visage::Canvas& canvas)
{
  canvas.setColor(0xfff3f3f3);
  canvas.roundedRectangle(0.f, 0.f, this->width(), this->height() * 2.f, 30.f);
}

MainEditor::MainEditor(const PlugState& p)
{
  plug_state = p;
  main_knobs_frame = std::make_unique<visage::Frame>();
  main_knobs_frame->onDraw() = [this](visage::Canvas& canvas) {
    // canvas.setColor(0xffff0000);
    // canvas.fill(0.f, 0.f, width(), height());
  };

  tmpFont = visage::Font(13.f, resources::fonts::montserrat_bold);

  setFlexLayout(true);
  this->layout().setFlexItemAlignment(visage::Layout::ItemAlignment::Center);

  main_knobs_frame->layout().setDimensions(80_vmin, 35_vmin);
  main_knobs_frame->layout().setFlex(true);
  main_knobs_frame->layout().setFlexRows(false);
  main_knobs_frame->layout().setFlexGap(2_vmin);
  main_knobs_frame->layout().setPadding(2_vmin);

  plug_state.plug_ui = this;

  float normdist = 0.2;

  view_ball = std::make_unique<ViewBall>(plug_state);
  addChild(view_ball.get());
  addChild(main_knobs_frame.get());

  view_ball->layout().setDimensions(45_vmin, 45_vmin);
  view_ball->layout().setMarginTop(10_vmin);
  view_ball->layout().setPadding(0.f);


  addKnob(kDecay, 0.5 - normdist, 0.61, 0.2);
  addKnob(kMasterVerbSize, 0.5, 0.61, 0.2);
  Knob* damp_knob = addKnob(kDampening, 0.5 + normdist, 0.61, 0.2);
  damp_knob->setNumDecimalDigits(0);
  damp_knob->setDynamicFontScaling(7);
  damp_knob->setFontSizeScale(1.08);
}

MainEditor::~MainEditor()
{
  // main_knobs_frame->removeAllChildren();
}

void MainEditor::resized()
{
  float centerx = width() / 2.f;
  float centery = height() / 2.f * 0.7;
  float size = width() / 3.f;
  float x = centerx - size / 2.f;
  float y = centery - size / 2.f;
  redraw();
}

void MainEditor::mouseDown(const visage::MouseEvent& e)
{
  state = !state;
  color = state ? 0xff000000 : 0xffff0000;

  if (e.isRightButton())
  {
    visage::PopupMenu menu;
    menu.addOption(0, "Take Screenshot");
    menu.addOption(1, "Toggle Debug Info");
    menu.addBreak();
    visage::PopupMenu sub_menu("Sub Menu");
    sub_menu.addOption(3, "Sub Item 1");
    sub_menu.addBreak();
    sub_menu.addOption(4, "Sub Item 2");
    sub_menu.addOption(5, "Sub Item 3");
    sub_menu.addOption(6, "Sub Item 4");
    menu.addSubMenu(sub_menu);
    visage::PopupMenu sub_menu2("Other Sub Menu");
    sub_menu2.addOption(7, "Other Sub Item 1");
    sub_menu2.addBreak();
    sub_menu2.addOption(8, "Other Sub Item 2");
    sub_menu2.addOption(9, "Other Sub Item 3");
    sub_menu2.addOption(10, "Other Sub Item 4");
    menu.addSubMenu(sub_menu2);
    menu.addBreak();
    menu.addOption(12, "Force Crash");
    menu.show(this->topParentFrame(), e.window_position);
  }
  redraw();
}


Knob* MainEditor::addKnob(int param, float xnorm, float ynorm, float sizenorm)
{
  std::unique_ptr<Knob> tmpKnob = std::make_unique<Knob>(plug_state, param, KnobPos(xnorm, ynorm, sizenorm));
  std::unique_ptr<visage::Frame> knobContainer = std::make_unique<visage::Frame>();
  knobContainer->onDraw() = [this](visage::Canvas& canvas) {
    // canvas.setColor(0xff00ff00);
    // canvas.fill(0.f, 0.f, width(), height());
  };

  std::unique_ptr<visage::Frame> text_label = std::make_unique<visage::Frame>();
  text_label->onDraw() = [f = text_label.get(), kb = tmpKnob.get()](visage::Canvas& canvas) {
    // canvas.setColor(0xffff2dddd);
    // canvas.rectangle(0.f, 0.f, f->width(), f->height());
    float font_size = f->width() * 0.13;
    float centery = f->bounds().yCenter();
    canvas.setColor(0xff444444);
    // canvas.rectangle(0.f, 0, f->width(), 8);
    canvas.text(kb->getKnobName(), visage::Font(font_size, resources::fonts::montserrat_bold), visage::Font::kCenter, 0.f, 0.f, f->width(), f->height());
  };
  knobContainer->layout().setFlex(true);
  knobContainer->layout().setFlexRows(true);
  knobContainer->layout().setFlexGrow(1.f);
  knobContainer->layout().setFlexItemAlignment(visage::Layout::ItemAlignment::Center);
  knobContainer->addChild(tmpKnob.get());
  knobContainer->addChild(text_label.get());
  tmpKnob->layout().setDimensions(100_vmin, 100_vmin);
  // tmpKnob->layout().setMargin(4.f);
  text_label->layout().setDimensions(100_vmin, 30_px);
  main_knobs_frame->addChild(knobContainer.get());
  UIKnob k;
  k.knob = std::move(tmpKnob);
  k.parent = std::move(knobContainer);
  k.text_label = std::move(text_label);
  knobs.push_back(std::move(k));
  Knob* out;
  for (const auto& uiknob : knobs)
  {
    if (uiknob.knob->getParam() == param)
    {
      return uiknob.knob.get();
    }
  }
}

Knob* MainEditor::getKnobByParam(int param)
{
  // for (Knob* k : knobs)
  //{
  //   if (k->getParam() == param)
  //   {
  //     return k;
  //   }
  // }
  return nullptr;
}

void MainEditor::setKnobBounds()
{
}
