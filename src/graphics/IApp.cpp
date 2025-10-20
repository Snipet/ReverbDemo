#include "IApp.h"

using namespace visage::dimension;

VISAGE_THEME_COLOR(PopupMenuBackground, 0xffeeeeee);
VISAGE_THEME_COLOR(PopupMenuText, 0xff222222);
VISAGE_THEME_COLOR(PopupMenuSelection, 0xff3377ff);

IApp::IApp(iplug::Plugin* plug)
{
  //assert(plug);
  plug_state.plug = plug;
  app_ = std::make_unique<visage::ApplicationWindow>();
  pluginui = std::make_unique<PluginUI>(plug_state);
  header_ = std::make_unique<Header>(plug_state);
  app_->onDraw() = [this](visage::Canvas& canvas) {
    canvas.setColor(0xff505050);
    canvas.fill(0, 0, app_->width(), app_->height());
    canvas.setColor(0x45000000);
    canvas.roundedRectangleShadow(0.f, 60.f, app_->width(), app_->height(), 30.f, 25.f);

    //canvas.setColor(0x45000000);
    //canvas.roundedRectangleShadow(0.f, 60.f, app_->width(), app_->height(), 30.f, 25.f);

    //canvas.setColor(theme_->getBackground2Color().getHex());
    //canvas.roundedRectangle(0.f, 60.f, app_->width(), app_->height(), 30.f);
    //app_->redraw();
  };

  palette.setColor(PopupMenuBackground, 0xffeeeeee);
  palette.setColor(PopupMenuText, 0xff222222);
  palette.setColor(PopupMenuSelection, 0xff3377ff);
  app_->setPalette(&palette);

}

IApp::~IApp()
{
}

void IApp::SetScale(float scale)
{
  app_->setDpiScale(scale);
  app_->redraw();
}

void* IApp::OpenWindow(void* pParent, int width, int height)
{
  visage::Dimension w = visage::Dimension::nativePixels(width);
  visage::Dimension h = visage::Dimension::nativePixels(height);
  app_->layout().setFlex(true);
  app_->layout().setFlexRows(true);
  app_->layout().setFlexItemAlignment(visage::Layout::ItemAlignment::Center);
  app_->addChild(header_.get());
  app_->addChild(pluginui.get());
  header_->layout().setWidth(100_vmax);
  pluginui->layout().setWidth(100_vmax);
  header_->layout().setHeight(10_vmin);
  pluginui->layout().setHeight(100_vmin);


  //app_->addChild(pluginui);
  //app_->addChild(header_);
  //float ycross = app_->height() / 10.f;
  //pluginui->setBounds(0.f, ycross, app_->width(), app_->height() - ycross);
  //header_->setBounds(0.f, 0.f, app_->width(), ycross);
  //app_->redraw();
  //app_ = std::make_unique<visage::ApplicationEditor>();
  //visage::IBounds bounds = visage::computeWindowBounds(80, 60);
  //app_->setBounds(0, 0, bounds.width(), bounds.height());

  //window_ = visage::createPluginWindow(app_->width(), app_->height(), pParent);
  //window_->setFixedAspectRatio(app_->isFixedAspectRatio());
  //app_->addToWindow(window_.get());
  //window_->show();
  //return window_.get()->nativeHandle();
  app_->show(w, h, pParent);
  return nullptr;
}

void IApp::CloseWindow() {
  app_->removeAllChildren();
  app_->close();
}

void IApp::Resize(int width, int height) {
}