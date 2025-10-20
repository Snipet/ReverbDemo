#pragma once
#include "../PlugState.h"
#include "visage/ui.h"
#include "DSPObject.h"

class MasterEffect : public visage::Frame
{
public:
  MasterEffect(const PlugState& plug, std::string name);
  ~MasterEffect();

  void draw(visage::Canvas& canvas) override;
  void mouseDown(const visage::MouseEvent& e) override;
  void mouseEnter(const visage::MouseEvent& e) override;
  void mouseExit(const visage::MouseEvent& e) override;
  void mouseMove(const visage::MouseEvent& e) override;
  void resized() override;
  void initDefaultGraph();

  bool getIsExpanded() { return expanded; }
  std::string getName() { return name; }


private:
  void checkMouseOver(const visage::MouseEvent& e);

  std::string name;
  PlugState plug_state;
  std::vector<ObjectParam*> params;
  bool expanded;
  bool isContainer;
  visage::Bounds edit_button_bounds;
  bool mouse_over_edit;
  std::unique_ptr<DSPObject> object;
};