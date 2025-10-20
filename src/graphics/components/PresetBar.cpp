#include "PresetBar.h"
#include "assets/fonts/fonts.h"

using namespace visage::dimension;

PresetBar::PresetBar(const PlugState& plug)
{
  plug_state = plug;
  layout().setPaddingBottom(20_vmin);
  layout().setPaddingTop(20_vmin);
  back_preset = std::make_unique<visage::Frame>();
  back_preset->onDraw() = [f = back_preset.get()](visage::Canvas& canvas) {
    //canvas.setColor(0xffff0000);
    //canvas.rectangle(0, 0, f->width(), f->height());
    float padding = 1.f;
    float ypadding = f->height() * 0.1;
    canvas.setColor(0xff757575);
    float line_width = f->width() * 0.18;
    canvas.segment(f->width() - line_width, line_width + ypadding, line_width, f->height() * 0.5, line_width, true);
    canvas.segment(line_width, f->height() * 0.5, f->width() - line_width, f->height() - line_width - ypadding, line_width, true);
  };

  back_preset->onMouseEnter() = [f = back_preset.get()](const visage::MouseEvent& e) { f->setCursorStyle(visage::MouseCursor::Pointing); };

  back_preset->onMouseExit() = [f = back_preset.get()](const visage::MouseEvent& e) { f->setCursorStyle(visage::MouseCursor::Arrow); };

  forward_preset = std::make_unique<visage::Frame>();
  forward_preset->onDraw() = [f = forward_preset.get()](visage::Canvas& canvas) {
    //canvas.setColor(0xffff0000);
    //canvas.rectangle(0, 0, f->width(), f->height());
    float ypadding = f->height() * 0.1;
    canvas.setColor(0xff757575);
    float line_width = f->width() * 0.18;
    canvas.segment(line_width, line_width + ypadding, f->width() - line_width, f->height() * 0.5, line_width, true);
    canvas.segment(f->width() - line_width, f->height() * 0.5, line_width, f->height() - line_width - ypadding, line_width, true);
  };

  forward_preset->onMouseEnter() = [f = forward_preset.get()](const visage::MouseEvent& e) { f->setCursorStyle(visage::MouseCursor::Pointing);
  };

  forward_preset->onMouseExit() = [f = forward_preset.get()](const visage::MouseEvent& e) { f->setCursorStyle(visage::MouseCursor::Arrow);
  };

  text_bar = std::make_unique<visage::Frame>();
  text_bar->onDraw() = [f = text_bar.get()](visage::Canvas& canvas) {
    float padding = 1.f;
    canvas.setColor(0xff666666);
    canvas.roundedRectangle(padding, padding, f->width() - padding * 2.f, f->height() - padding * 2.f, f->height() * 0.4);
    canvas.setColor(0xff757575);
    canvas.roundedRectangleBorder(0, 0, f->width(), f->height(), f->height() * 0.4, padding);

    float font_size = f->height() * 0.56;
    canvas.setColor(0xffeeeeee);
    canvas.text("Nostalgic Reverb A", visage::Font(font_size, resources::fonts::montserrat_regular), visage::Font::kCenter, 0, 0, f->width(), f->height());
  };

  layout().setFlex(true);
  layout().setFlexRows(false);
  addChild(back_preset.get());
  addChild(text_bar.get());
  addChild(forward_preset.get());
  back_preset->layout().setFlexGrow(0.05);
  forward_preset->layout().setFlexGrow(0.05);
  text_bar->layout().setFlexGrow(1.f);
  text_bar->layout().setMarginLeft(3.f);
  text_bar->layout().setMarginRight(3.f);
}

void PresetBar::draw(visage::Canvas& canvas) {
  canvas.setColor(0xffff0000);
  //canvas.rectangle(0, 0, width(), height());
}
