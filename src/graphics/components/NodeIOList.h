#pragma once

#include "visage/ui.h"
#include "DSPObject.h"

class NodeIOListItem : public visage::Frame {
public:
  NodeIOListItem(std::string name, const visage::Font& font);
  ~NodeIOListItem();

  void draw(visage::Canvas& canvas);

  float getHeight() { return height_; }

private:
  std::string name;
  visage::Font font;
  float height_;
};

class NodeIOList : public visage::Frame {
public:
  NodeIOList(bool isInputs);
  ~NodeIOList();

  void draw(visage::Canvas& canvas);
  void setCurrentNode(DSPNode* node);
  void resized() override;

private:
  DSPNode* current_node;
  bool isInputs;
  std::vector<std::unique_ptr<NodeIOListItem>> items;
  visage::Font label_font;
};