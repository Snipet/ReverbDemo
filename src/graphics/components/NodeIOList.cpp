#include "NodeIOList.h"
#include "assets/fonts/fonts.h"

using namespace visage::dimension;

NodeIOListItem::NodeIOListItem(std::string name, const visage::Font& font)
{
  this->name = name;
  this->font = font;
  this->height_ = font.size() * 1.5;
  layout().setWidth(100_vw);
  layout().setHeight(height_);
}

NodeIOListItem::~NodeIOListItem() {}

void NodeIOListItem::draw(visage::Canvas& canvas)
{
  canvas.setColor(0xffffff00);
  canvas.rectangle(0, 0, width(), height());
  canvas.setColor(0xff000000);
  canvas.text(name, font, visage::Font::kLeft, 0, 0, width(), height());
}

//===========================================================================================

NodeIOList::NodeIOList(bool isInputs)
{
  this->isInputs = isInputs;
  current_node = nullptr;
  label_font = visage::Font(12, resources::fonts::montserrat_regular);
  layout().setFlex(true);
  layout().setFlexRows(true);
}

NodeIOList::~NodeIOList() {

}

void NodeIOList::draw(visage::Canvas& canvas)
{
  canvas.setColor(0xffff0000);
  canvas.rectangle(0, 0, width(), height());
}


void NodeIOList::setCurrentNode(DSPNode* node)
{
  removeAllChildren();
  current_node = node;
  items.resize(0);
  auto* ports = (isInputs ? &current_node->inputPorts : &current_node->outputPorts);
  if (node && ports->size())
  {
    for (auto& port : *ports)
    {
      items.push_back(std::make_unique<NodeIOListItem>(port, label_font));
    }

    //layout().setHeight(visage::Dimension::logicalPixels(items[0]->getHeight() * items.size()));
    for (auto& item : items)
    {
      addChild(item.get());
    }
  }
  else
  {
    //layout().setHeight(visage::Dimension::logicalPixels(0));
  }
  redraw();
}

void NodeIOList::resized()
{
  if (current_node)
  {
    auto* ports = (isInputs ? &current_node->inputPorts : &current_node->outputPorts);
    if (ports->size())
    {
      layout().setHeight(visage::Dimension::logicalPixels(items[0]->getHeight() * items.size()));
    }
    else
    {
      layout().setHeight(visage::Dimension::logicalPixels(0));
    }
  }
  else
  {
    layout().setHeight(visage::Dimension::logicalPixels(0));
  }
}