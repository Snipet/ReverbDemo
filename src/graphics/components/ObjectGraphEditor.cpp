#include "ObjectGraphEditor.h"
#include "assets/fonts/fonts.h"
#include "assets/svgs/svgs.h"

ObjectGraphEditor::ObjectGraphEditor(DSPObject* obj)
  : object(obj)
{
  node_text_font_dsize = 14.f;
  node_label_text_font_dsize = 10.f;
  node_text_font = visage::Font(node_text_font_dsize, resources::fonts::montserrat_regular);
  node_label_text_font = visage::Font(node_label_text_font_dsize, resources::fonts::montserrat_regular);
  debug_font = visage::Font(10, resources::fonts::montserrat_regular);
  connection_spacing = 20.f;
  node_top_bottom_padding = 40.f;
  node_width = 80.f;
  connection_radius = 4.f;
  offset_x = 0;
  offset_y = 0;
  selected_point.index = -1;
  hovered_point.index = -1;
  target_point.index = -1;
  selected_nodes.resize(0);
  dragging_type = EDraggingType::kNotSet;
  editing_action = EEditingAction::kNone;
  existing_connection.fromNodeId = "";
  existing_connection.toNodeId = "";
  existing_connection.inputPort = "";
  existing_connection.outputPort = "";
  zoom_scale = 1.f;
  starting_selectionbox_point = visage::Point(0, 0);
  setupMenus();
  show_debug_text = true;
}

ObjectGraphEditor::~ObjectGraphEditor() {}

void ObjectGraphEditor::draw(visage::Canvas& canvas)
{
  canvas.setColor(0xffeeeeee);
  canvas.fill(0, 0, width(), height());

  auto& graph = object->getGraph();

  canvas.setColor(0xaa444444);
  for (const auto& conn : graph.getConnections())
  {
    canvas.segment(getXPosition(conn.fromPoint.x), getYPosition(conn.fromPoint.y), getXPosition(conn.toPoint.x), getYPosition(conn.toPoint.y), scaleForZoom(4.f), true);
  }

  switch (editing_action)
  {
  case EEditingAction::kCreatingConnection: {
    visage::Point from = selected_nodes[0]->outputPortPoints[selected_point.index];
    canvas.segment(getXPosition(from.x), getYPosition(from.y), last_mouse_x, last_mouse_y, scaleForZoom(4.f), true);
  }
  break;
  case EEditingAction::kDraggingExistingConnection: {
    visage::Point from = existing_connection.fromPoint;
    canvas.segment(getXPosition(from.x), getYPosition(from.y), last_mouse_x, last_mouse_y, scaleForZoom(4.f), true);
  }
  break;
  }


  for (auto& [id, node] : graph.getNodes())
  {
    unsigned int nodeBackColor = node->color.toARGB() & (node->mouse_over ? 0xaaffffff : 0xffffffff);
    bool isSelectedNode = (std::find(selected_nodes.begin(), selected_nodes.end(), node.get()) != selected_nodes.end());
    unsigned int nodeBorderColor = (isSelectedNode ? 0xffff0000 : 0x66000000);
    if (isSelectedNode)
    {
      canvas.setColor(0xffff0000);
    }
    canvas.setColor(nodeBackColor);
    canvas.roundedRectangle(getXPosition(node->bounds.x()), getYPosition(node->bounds.y()), scaleForZoom(node->bounds.width()), scaleForZoom(node->bounds.height()), scaleForZoom(8.f));
    // canvas.roundedRectangle(node->bounds.x() + offset_x, node->bounds.y() + offset_y, node->bounds.width(), node->bounds.height(), 8.f);
    canvas.setColor(nodeBorderColor);
    canvas.roundedRectangleBorder(getXPosition(node->bounds.x()), getYPosition(node->bounds.y()), scaleForZoom(node->bounds.width()), scaleForZoom(node->bounds.height()), scaleForZoom(8.f), 2.f);
    canvas.setColor(useWhiteText(nodeBackColor) ? 0xffeeeeee : 0xff222222);
    canvas.text(visage::String(id), node_label_text_font, visage::Font::kCenter, getXPosition(node->x), getYPosition(node->y), scaleForZoom(node->bounds.width()), node_label_text_font.size() * 1.2);
    for (int i = 0; i < node->inputPorts.size(); i++)
    {
      visage::Point point = node->inputPortPoints[i];
      float x = point.x - connection_radius;
      float y = point.y - connection_radius;
      bool is_selected_point = selected_point.equals(node.get(), i, true);
      bool is_hovered_point = hovered_point.equals(node.get(), i, true);
      bool is_target_point = target_point.equals(node.get(), i, true);
      canvas.setColor(0xff222222 | (is_selected_point ? 0xffffffff : (is_hovered_point ? 0xffaaaaaa : 0xff000000)));
      canvas.circle(getXPosition(x), getYPosition(y), scaleForZoom(connection_radius) * 2.f);

      canvas.setColor(useWhiteText(nodeBackColor) ? 0xffeeeeee : 0xff222222);
      float font_size = node_label_text_font.size();
      const float font_padding = 10.f;
      canvas.text(node->inputPorts[i], node_label_text_font, visage::Font::kLeft, getXPosition(x + font_padding), getYPosition(y - node_label_text_font_dsize * 0.5),
                  scaleForZoom(node->bounds.width() * 0.5), font_size);

      if (is_target_point)
      {
        float ring_radius = connection_radius * 2.f;
        x = point.x - ring_radius;
        y = point.y - ring_radius;
        canvas.setColor(0xff333333);
        canvas.ring(getXPosition(x), getYPosition(y), scaleForZoom(ring_radius * 2.f), 1.f);
      }
    }

    for (int i = 0; i < node->outputPorts.size(); i++)
    {
      visage::Point point = node->outputPortPoints[i];
      float x = point.x - connection_radius;
      float y = point.y - connection_radius;
      bool is_selected_point = selected_point.equals(node.get(), i, false);
      bool is_hovered_point = hovered_point.equals(node.get(), i, false);
      canvas.setColor(0xff222222 | (is_selected_point ? 0xffffffff : (is_hovered_point ? 0xffaaaaaa : 0xff000000)));
      canvas.circle(getXPosition(x), getYPosition(y), scaleForZoom(connection_radius) * 2.f);

      canvas.setColor(useWhiteText(nodeBackColor) ? 0xffeeeeee : 0xff222222);
      float font_size = node_label_text_font.size();
      const float font_padding = 5.f;
      canvas.text(node->outputPorts[i], node_label_text_font, visage::Font::kRight, getXPosition(x - node->bounds.width() * 0.5), getYPosition(y - node_label_text_font_dsize * 0.5),
                  scaleForZoom(node->bounds.width() * 0.5), font_size);
    }
  }

  if (dragging_type == EDraggingType::kSelecting)
  {
    float boxx = getXPosition(starting_selectionbox_point.x);
    float boxy = getYPosition(starting_selectionbox_point.y);
    canvas.setColor(0x660088ff);
    canvas.roundedRectangle(boxx, boxy, last_mouse_x - boxx, last_mouse_y - boxy, 3.f);
    canvas.setColor(0xaa0088ff);
    canvas.roundedRectangleBorder(boxx, boxy, last_mouse_x - boxx, last_mouse_y - boxy, 3.f, 1.f);
  }

  canvas.setColor(0xffffffff);
  canvas.svg(resources::svgs::add_node, add_node_bounds.x(), add_node_bounds.y(), add_node_bounds.width(), add_node_bounds.height());

  // Debug area
  if (show_debug_text)
  {
    canvas.setColor(0xff333333);
    canvas.rectangle(debug_info_bounds.x(), debug_info_bounds.y(), debug_info_bounds.width(), debug_info_bounds.height());
    canvas.setColor(0xffffffff);
    visage::String str;
    str += "Selected Node: ";
    if (selected_nodes.size() > 0)
    {
      str += selected_nodes[0]->id;
    }
    else
    {
      str += "None";
    }

    str += "\nSelected Conn: ";
    str += "\n -Index: ";
    str += (int)selected_point.index;
    str += "\n -Is input: ";
    str += (selected_point.isInput ? "Yes" : "No");

    str += "\nHovered Conn: ";
    str += "\n -Index: ";
    str += (int)hovered_point.index;
    str += "\n -Is input: ";
    str += (hovered_point.isInput ? "Yes" : "No");

    if (target_point.node && target_point.isInput)
    {
      str += "\nTarget Conn: ";
      str += "\n -NodeID: ";
      str += target_point.node->id;
      str += "\n -Index: ";
      str += (int)target_point.index;
    }

    str += "\nDragging: ";
    switch (dragging_type)
    {
    case EDraggingType::kNode:
      str += "Node";
      break;
    case EDraggingType::kEditor:
      str += "Editor";
      break;
    case EDraggingType::kConnection:
      str += "Conn";
      break;
    case EDraggingType::kNotSet:
      str += "None";
      break;
    }

    bool should_show_existing_conn = false;

    str += "\nEAction: ";
    switch (editing_action)
    {
    case EEditingAction::kCreatingConnection:
      str += "CreateConn";
      break;
    case EEditingAction::kDraggingExistingConnection:
      str += "DragExistingCon";
      should_show_existing_conn = true;
      break;
    case EEditingAction::kNone:
      str += "None";
      break;
    }

    if (should_show_existing_conn)
    {
      str += "\nExisting Conn: ";
      str += "\n -FromId: ";
      str += existing_connection.fromNodeId;
      str += "\n -Output Port: ";
      str += existing_connection.outputPort;
      str += "\n -ToId: ";
      str += existing_connection.toNodeId;
      str += "\n -Input Port: ";
      str += existing_connection.inputPort;
    }

    str += "\nZoom: ";
    str += visage::String(zoom_scale);
    str += "\nOffsetX: ";
    str += visage::String(offset_x);
    str += "\nOffsetY: ";
    str += visage::String(offset_y);

    visage::Text debugText(str, debug_font, visage::Font::kTopLeft, true);
    canvas.text(&debugText, debug_info_bounds.x(), debug_info_bounds.y(), debug_info_bounds.width(), debug_info_bounds.height());
  }
}

void ObjectGraphEditor::calculateAllNodeBounds()
{
  auto& nodes = object->getGraph().getNodes();
  for (auto& [id, node] : nodes)
  {
    recalculateNodeBounds(node.get());
  }

  // Calculate connection points
  recalculateConnectionPoints();
  redraw();
}

void ObjectGraphEditor::recalculateNodeBounds(DSPNode* node)
{
  const float hitbox_bias = 10.f; // Must include connectors
  int maxIO = std::max(node->inputPorts.size(), node->outputPorts.size());
  float height = std::max(0, maxIO - 1) * connection_spacing + node_top_bottom_padding * 2.f;
  node->bounds = visage::Bounds(node->x, node->y, node_width, height);
  node->hitbox = visage::Bounds(node->x - hitbox_bias, node->y - hitbox_bias, node_width + hitbox_bias * 2.f, height + hitbox_bias * 2.f);

  node->inputPortPoints.resize(node->inputPorts.size());
  float y = node_top_bottom_padding + node->y;
  float x = node->x;
  for (int i = 0; i < node->inputPorts.size(); i++)
  {
    node->inputPortPoints[i] = visage::Point(x, y);
    y += connection_spacing;
  }

  node->outputPortPoints.resize(node->outputPorts.size());
  y = node_top_bottom_padding + node->y;
  x = node->x + node->bounds.width();
  for (int i = 0; i < node->outputPorts.size(); i++)
  {
    node->outputPortPoints[i] = visage::Point(x, y);
    y += connection_spacing;
  }
}

void ObjectGraphEditor::recalculateConnectionPoints()
{
  auto& nodes = object->getGraph().getNodes();
  for (auto& conn : object->getGraph().getConnections())
  {
    DSPNode* fromNode = nodes[conn.fromNodeId].get();
    DSPNode* toNode = nodes[conn.toNodeId].get();
    int fromNodeIndex = std::distance(fromNode->outputPorts.begin(), std::find(fromNode->outputPorts.begin(), fromNode->outputPorts.end(), conn.outputPort));
    int toNodeIndex = std::distance(toNode->inputPorts.begin(), std::find(toNode->inputPorts.begin(), toNode->inputPorts.end(), conn.inputPort));
    conn.fromPoint = fromNode->outputPortPoints[fromNodeIndex];
    conn.toPoint = toNode->inputPortPoints[toNodeIndex];
  }
}

ConnectionPoint ObjectGraphEditor::getConnectionPoint(const visage::MouseEvent& e)
{
  auto& nodes = object->getGraph().getNodes();
  for (auto& [id, node] : nodes)
  {
    ConnectionPoint p = getConnectionPoint(e, node.get());
    if (p.index != -1)
    {
      return p;
    }
  }
  ConnectionPoint p;
  return p;
}

ConnectionPoint ObjectGraphEditor::getConnectionPoint(const visage::MouseEvent& e, DSPNode* node)
{
  visage::Point mousePoint(getInvXPosition(e.position.x), getInvYPosition(e.position.y));
  ConnectionPoint connectionPoint;
  connectionPoint.index = -1;
  // Check the selected node's connections
  for (int i = 0; i < node->inputPortPoints.size(); i++)
  {
    visage::Point delta = mousePoint - node->inputPortPoints[i];
    if (delta.squareMagnitude() < connection_radius * connection_radius)
    {
      connectionPoint.index = i;
      connectionPoint.node = node;
      connectionPoint.isInput = true;
      return connectionPoint;
    }
  }

  for (int i = 0; i < node->outputPortPoints.size(); i++)
  {
    visage::Point delta = mousePoint - node->outputPortPoints[i];
    if (delta.squareMagnitude() < connection_radius * connection_radius)
    {
      connectionPoint.index = i;
      connectionPoint.node = node;
      connectionPoint.isInput = false;
      return connectionPoint;
    }
  }

  return connectionPoint;
}

void ObjectGraphEditor::setCurrentObject(DSPObject* obj)
{
  object = obj;
  calculateAllNodeBounds();
}

void ObjectGraphEditor::mouseDown(const visage::MouseEvent& e)
{
  last_mouse_x = e.position.x;
  last_mouse_y = e.position.y;

  visage::Point offsetPoint(offset_x, offset_y);

  dragging_type = EDraggingType::kNotSet;

  // Check if mouse is inside a node's hitbox
  auto& nodes = object->getGraph().getNodes();
  auto& graph = object->getGraph();
  bool userSelectedNode = false;
  for (auto& [id, node] : nodes)
  {
    if (node->hitbox.contains(getInvXPosition(e.position.x), getInvYPosition(e.position.y)))
    {
      if (selected_nodes.size() <= 1) //If there are multiple selected nodes from selection box, do not reset them.
      {
        setSingleSelectedNode(node.get());
      }
      if (e.isLeftButton())
      {
        dragging_type = EDraggingType::kNode;
        userSelectedNode = true;
      }
      break;
    }
  }


  if (selected_nodes.size() == 1 && userSelectedNode) // Only one selected node
  {

    visage::Point mousePoint = e.position - offsetPoint;
    // Check the selected node's connections
    selected_point = getConnectionPoint(e, selected_nodes[0]);
    if (e.isLeftButton() && selected_point.index != -1)
    {
      dragging_type = EDraggingType::kConnection;
      if (!selected_point.isInput)
      {
        editing_action = EEditingAction::kCreatingConnection;
      }
      else
      {
        // Check if connection at point actually exists

        // We know that the current selected point is an input, so we need to get the
        // corresponding connection with that input (an input can only have one connection)
        std::string toId = selected_nodes[0]->id;
        std::string inputPort = selected_nodes[0]->inputPorts[selected_point.index];
        if (graph.connectionExists(graph.getConnectionIterFromInput(toId, inputPort)))
        {
          existing_connection = graph.getConnectionFromInput(toId, inputPort);

          // Delete existing connection (the user can change their mind and reconnect it
          graph.eraseConnector(existing_connection.fromNodeId, existing_connection.outputPort, existing_connection.toNodeId, existing_connection.inputPort);
          editing_action = EEditingAction::kDraggingExistingConnection;
        }
      }
    }
  }


  if (dragging_type == EDraggingType::kNotSet)
  {
    if (e.isLeftButton())
    {
      if (!e.isCtrlDown())
      {
        // User is dragging the editor
        selected_nodes.resize(0);
        notifyNewSelectedNode();
        dragging_type = EDraggingType::kEditor;
      }
      else
      {
        // User is dragging a selection box
        dragging_type = EDraggingType::kSelecting;
        starting_selectionbox_point = visage::Point(getInvXPosition(e.position.x), getInvYPosition(e.position.y));
      }
    }
  }

  if (e.isRightButton())
  {
    if (noSelectedNode())
    {
      // User right clicked on editor
      editor_rightclick_menu.show(this, e.window_position);
    }
  }

  redraw();
}

void ObjectGraphEditor::mouseUp(const visage::MouseEvent& e)
{
  setCursorStyle(visage::MouseCursor::Arrow);

  if (editing_action == EEditingAction::kCreatingConnection && target_point.index != -1)
  {
    // User has create a new connection
    std::string sourceId = selected_point.node->id;
    std::string sourcePort = selected_point.node->outputPorts[selected_point.index];
    std::string targetId = target_point.node->id;
    std::string targetPort = target_point.node->inputPorts[target_point.index];
    object->getGraph().connect(sourceId, sourcePort, targetId, targetPort);
    recalculateConnectionPoints();
  }
  else if (editing_action == EEditingAction::kDraggingExistingConnection && target_point.index != -1)
  {
    std::string sourceId = existing_connection.fromNodeId;
    std::string sourcePort = existing_connection.outputPort;
    std::string targetId = target_point.node->id;
    std::string targetPort = target_point.node->inputPorts[target_point.index];
    object->getGraph().connect(sourceId, sourcePort, targetId, targetPort);
    recalculateConnectionPoints();
  }

  dragging_type = EDraggingType::kNotSet;
  editing_action = EEditingAction::kNone;
  target_point = ConnectionPoint();
  redraw();
}

void ObjectGraphEditor::mouseEnter(const visage::MouseEvent& e) {}
void ObjectGraphEditor::mouseExit(const visage::MouseEvent& e) {}
void ObjectGraphEditor::mouseDrag(const visage::MouseEvent& e)
{
  // setCursorStyle(visage::MouseCursor::Dragging);
  float deltaX = last_mouse_x - e.position.x;
  float deltaY = last_mouse_y - e.position.y;
  last_mouse_x = e.position.x;
  last_mouse_y = e.position.y;
  switch (dragging_type)
  {
  case EDraggingType::kEditor: {
    offset_x += -deltaX / zoom_scale;
    offset_y += -deltaY / zoom_scale;
    redraw();
  }
  break;
  case EDraggingType::kNode: {
    for (DSPNode* node : selected_nodes)
    {
      node->x += -deltaX / zoom_scale;
      node->y += -deltaY / zoom_scale;
      recalculateNodeBounds(node);
    }
    recalculateConnectionPoints();
    redraw();
  }
  break;
  case EDraggingType::kSelecting:
  {
    visage::Bounds selectionBounds(
      starting_selectionbox_point.x, starting_selectionbox_point.y, getInvXPosition(last_mouse_x) - starting_selectionbox_point.x, getInvYPosition(last_mouse_y) - starting_selectionbox_point.y);
    //Iterate over nodes to see if each one overlaps selectionBounds. If so, it is added to selected_nodes
    for (auto& [id, node] : object->getGraph().getNodes())
    {
      
      if (selectionBounds.overlaps(node->bounds))
      {
        //Node is selected
        if (!selectedNodesContain(node.get()))
        {
          //Add to selected nodes
          selected_nodes.push_back(node.get());
        }
      }
      else
      {
        //Not selected
        auto iter = std::find(selected_nodes.begin(), selected_nodes.end(), node.get());
        if (iter != selected_nodes.end())
        {
          selected_nodes.erase(iter);
        }
      }
    }

    redraw();
  }
  break;
  }

  if (editing_action == EEditingAction::kCreatingConnection)
  {
    // User is creating a new connection
    target_point = getConnectionPoint(e);
    redraw();
  }

  switch (editing_action)
  {
  case EEditingAction::kCreatingConnection:
  case EEditingAction::kDraggingExistingConnection: {
    target_point = getConnectionPoint(e);
    redraw();
  }
  break;
  }
}

void ObjectGraphEditor::mouseMove(const visage::MouseEvent& e)
{
  auto& nodes = object->getGraph().getNodes();
  bool needs_redraw = false;
  for (auto& [id, node] : nodes)
  {
    bool mouse_over_hitbox = node->hitbox.contains(getInvXPosition(e.position.x), getInvYPosition(e.position.y));
    bool mouse_over = node->bounds.contains(getInvXPosition(e.position.x), getInvYPosition(e.position.y));
    if (mouse_over != node->mouse_over)
    {
      needs_redraw = true;
    }
    node->mouse_over = mouse_over;

    if (mouse_over_hitbox)
    {
      hovered_point = getConnectionPoint(e, node.get());
      needs_redraw = true;
    }
  }

  if (needs_redraw)
  {
    redraw();
  }
}

bool ObjectGraphEditor::mouseWheel(const visage::MouseEvent& e)
{
  float last_zoom = zoom_scale;
  zoom_scale += e.wheel_delta_y * 0.05;
  zoom_scale = std::max(0.1f, zoom_scale);
  float delta = zoom_scale - last_zoom;
  node_text_font = visage::Font(scaleForZoom(node_text_font_dsize), resources::fonts::montserrat_regular);
  node_label_text_font = visage::Font(scaleForZoom(node_label_text_font_dsize), resources::fonts::montserrat_regular);
  offset_x -= (e.position.x * delta) / (zoom_scale);
  offset_y -= (e.position.y * delta) / (zoom_scale);
  redraw();
  return false;
}

void ObjectGraphEditor::createNewDefaultNode(const visage::Point& point)
{
  std::string id = object->getGraph().addNode("New Node", {"Input"}, {"Output"}, point.x, point.y);
  recalculateNodeBounds(object->getGraph().getNodes()[id].get());
  redraw();
}

void ObjectGraphEditor::renameNode(std::string oldId, std::string newId)
{
  object->getGraph().renameNode(oldId, newId);
  redraw();
}

DSPNode* ObjectGraphEditor::getSelectedNode()
{
  if (selected_nodes.size() > 0)
  {
    return selected_nodes[0];
  }
  else
  {
    return nullptr;
  }
}

void ObjectGraphEditor::resized()
{
  float padding = 10.f;
  float size = 60.f;
  add_node_bounds = visage::Bounds(padding, height() - padding - size, size, size);
  const float debug_info_size = 150.f;
  debug_info_bounds = visage::Bounds(width() - debug_info_size, 0.f, debug_info_size, debug_info_size * 1.5f);
}

bool ObjectGraphEditor::useWhiteText(unsigned int color)
{
  uint8_t r = (color >> 16) & 0xff;
  uint8_t g = (color >> 8) & 0xff;
  uint8_t b = color & 0xff;
  float luminance = (0.299f * r) + (0.587f * g) + (0.114f * b);
  return luminance < 186.0f;
}


void ObjectGraphEditor::setupMenus()
{
  editor_rightclick_menu.addOption(0, "New Node");
  editor_rightclick_menu.onSelection() = [&](int option) { createNewDefaultNode(visage::Point(getInvXPosition(last_mouse_x), getInvYPosition(last_mouse_y))); };
}