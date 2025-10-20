#pragma once

#pragma once
#include "visage/ui.h"
#include "DSPObject.h"



enum class EDraggingType
{
  kEditor, //Dragging editor
  kConnection, //Dragging either new or existing connection
  kNode,    //Dragging node
  kSelecting, //Updating selection box
  kNotSet
};

enum class EEditingAction
{
  kCreatingConnection,         //Creating new connection between two nodes
  kDraggingExistingConnection, //Dragging existing connection between two nodes
  kNone
};

struct ConnectionPoint
{
  size_t index; //-1 if invalid
  bool isInput;
  DSPNode* node;
  ConnectionPoint()
    : index(-1)
    , isInput(false)
    , node(nullptr)
  {

  }

  bool equals(DSPNode* otherNode, size_t otherIndex, bool shouldBeInput) { return (node == otherNode && index == otherIndex && (shouldBeInput ? isInput : !isInput));
  }
};

class ObjectGraphEditor : public visage::Frame
{
public:
  ObjectGraphEditor(DSPObject* obj);
  ~ObjectGraphEditor();
  void draw(visage::Canvas& canvas) override;
  void mouseDown(const visage::MouseEvent& e) override;
  void mouseUp(const visage::MouseEvent& e) override;
  void mouseMove(const visage::MouseEvent& e) override;
  void mouseEnter(const visage::MouseEvent& e) override;
  void mouseExit(const visage::MouseEvent& e) override;
  void mouseDrag(const visage::MouseEvent& e) override;
  bool mouseWheel(const visage::MouseEvent& e) override;
  void resized() override;
  void setCurrentObject(DSPObject* object);
  void calculateAllNodeBounds();
  void recalculateConnectionPoints();
  void recalculateNodeBounds(DSPNode* node);
  float getXPosition(float x) { return (x + offset_x) * zoom_scale; }
  float getYPosition(float y) { return (y + offset_y) * zoom_scale; }
  float scaleForZoom(float x) { return x * zoom_scale; }
  float getInvXPosition(float x) { return x / zoom_scale - offset_x; }
  float getInvYPosition(float y) { return y / zoom_scale - offset_y; }

  //Will scan all nodes
  ConnectionPoint getConnectionPoint(const visage::MouseEvent& e);

  //If the node in which the mouse is over is known
  ConnectionPoint getConnectionPoint(const visage::MouseEvent& e, DSPNode* node);

  DSPObject* getObject() { return object; }

  //Returns the topmost node in the vector of selected nodes. Will return nullptr if there are none.
  DSPNode* getSelectedNode();

  auto& onNewNodeSelection() {return selected_node_set_func; }
  void notifyNewSelectedNode() { selected_node_set_func.callback(getSelectedNode()); }
  void setSingleSelectedNode(DSPNode* node)
  {
    selected_nodes.resize(0);
    selected_nodes.push_back(node);
    notifyNewSelectedNode();
  }

  auto& onCreateNewNode() { return new_node_func; }
  void notifyCreateNewNode() { new_node_func.callback(); }
  void createNewDefaultNode(const visage::Point& point);
  void renameNode(std::string oldId, std::string newId);

  bool noSelectedNode() { return (selected_nodes.size() == 0); }
  bool selectedNodesContain(DSPNode* node) { return (std::find(selected_nodes.begin(), selected_nodes.end(), node) != selected_nodes.end()); }

  void toggleDebugText()
  {
    show_debug_text = !show_debug_text;
    redraw();
  }

private:
  DSPObject* object;
  visage::Font node_text_font;
  visage::Font node_label_text_font;
  float node_text_font_dsize;
  float node_label_text_font_dsize;
  visage::Font debug_font;
  visage::Bounds add_node_bounds;
  visage::Bounds add_node_shadow_bounds;
  visage::Bounds debug_info_bounds;
  visage::Point starting_selectionbox_point;
  float connection_spacing;
  float connection_radius;
  float node_top_bottom_padding;
  float node_width;
  float offset_x;
  float offset_y;
  float last_mouse_x;
  float last_mouse_y;
  float zoom_scale;
  EDraggingType dragging_type;
  std::vector<DSPNode*> selected_nodes;
  ConnectionPoint selected_point;
  ConnectionPoint hovered_point;
  ConnectionPoint target_point;
  EEditingAction editing_action;
  DSPConnection existing_connection;
  visage::PopupMenu editor_rightclick_menu;

  visage::CallbackList<void(DSPNode* node)> selected_node_set_func;
  visage::CallbackList<void()> new_node_func;

  bool show_debug_text;

  bool useWhiteText(unsigned int color);
  void setupMenus();
};