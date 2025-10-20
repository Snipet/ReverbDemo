#pragma once
#include "visage/ui.h"
#include "../PlugState.h"
#include "visage_widgets/color_picker.h"

//IMPORTANT CRITERIA:
// - NODE NAMES MUST BE UNIQUE


enum class EDSPNodeType
{
  kAudioInput, //Locked; n-channel audio input
  kAudioOutput, //Locked; n-channel audio output
  kParameterSource, //Linked to node parameters
  kImplementation,      //Directly linked to a hardcoded DSP algorithm
  kIntermediate, //User-defined node that can contain subgraphs
  kNotSet
};

struct DSPConnection
{
  std::string fromNodeId;
  std::string outputPort;
  std::string toNodeId;
  std::string inputPort;
  visage::Point fromPoint;
  visage::Point toPoint;
};

class DSPNode
{
public:
  std::string id;
  std::vector<std::string> inputPorts;
  std::vector<std::string> outputPorts;
  std::vector<visage::Point> inputPortPoints;
  std::vector<visage::Point> outputPortPoints;
  visage::Bounds bounds;
  visage::Bounds hitbox;
  float x, y;
  visage::Color color;
  bool mouse_over;
  EDSPNodeType type;

  DSPNode(std::string id, std::vector<std::string> in, std::vector<std::string> out, float x = 0, float y = 0)
    : id(std::move(id))
    , inputPorts(std::move(in))
    , outputPorts(std::move(out))
    , x(x)
    , y(y)
    , color(0xff555555)
    , inputPortPoints({})
    , outputPortPoints({})
    , mouse_over(false)
    , type(EDSPNodeType::kNotSet)
  {
  }

  bool canBeRenamed() { return (type == EDSPNodeType::kParameterSource || type == EDSPNodeType::kImplementation || type == EDSPNodeType::kIntermediate);
  }


};


class DSPGraph
{
private:
  std::unordered_map<std::string, std::unique_ptr<DSPNode>> nodes;
  std::vector<DSPConnection> connections;


public:

  DSPGraph() {
    connections.resize(0);
  }
  std::string addNode(std::string id, std::vector<std::string> inputs, std::vector<std::string> outputs, float x = 0, float y = 0);

  void addAudioInputNode(std::string id, std::vector<std::string> outputs, float x = 0, float y = 0) {
    std::string nodeId = addNode(id, {}, std::move(outputs), x, y);
    nodes[nodeId]->type = EDSPNodeType::kAudioInput;
  }

  void addAudioOutputNode(std::string id, std::vector<std::string> inputs, float x = 0, float y = 0)
  {
    std::string nodeId = addNode(id, std::move(inputs), {}, x, y);
    nodes[nodeId]->type = EDSPNodeType::kAudioOutput;
  }

  void addParametersNode(std::string id, std::vector<std::string> outputs, float x = 0, float y = 0)
  {
    std::string nodeId = addNode(id, {}, std::move(outputs), x, y);
    nodes[nodeId]->type = EDSPNodeType::kParameterSource;
  }

  void addImplementationNode(std::string id, std::vector<std::string> inputs, std::vector<std::string> outputs, float x = 0, float y = 0)
  {
    std::string nodeId = addNode(id, std::move(inputs), std::move(outputs), x, y);
    nodes[nodeId]->type = EDSPNodeType::kImplementation;
  }


  void renameNode(std::string oldId, std::string newId);


  void connect(const std::string& fromId, const std::string& outPort, const std::string& toId, const std::string& inPort) { connections.push_back({fromId, outPort, toId, inPort}); }

  std::unordered_map<std::string, std::unique_ptr<DSPNode>>& getNodes() { return nodes; }

  std::vector<DSPConnection>& getConnections() { return connections; }

  bool match(const DSPConnection& lhs, const DSPConnection& rhs) {
    return (lhs.fromNodeId == rhs.fromNodeId && lhs.toNodeId == rhs.toNodeId && lhs.outputPort == rhs.outputPort && lhs.inputPort == rhs.inputPort);
  }

  bool matchInputOnly(const DSPConnection& lhs, const DSPConnection& rhs) {
    return (lhs.toNodeId == rhs.toNodeId && lhs.inputPort == rhs.inputPort);
  }

  std::vector<DSPConnection>::iterator getConnectionIter(const std::string& fromId, const std::string& outPort, const std::string& toId, const std::string& inPort)
  {
    DSPConnection conn({fromId, outPort, toId, inPort});
    return std::find_if(connections.begin(), connections.end(), [&](DSPConnection elem) { return match(elem, conn); });
  }

  DSPConnection& getConnection(const std::string& fromId, const std::string& outPort, const std::string& toId, const std::string& inPort) {
    return *getConnectionIter(fromId, outPort, toId, inPort);
  }



  std::vector<DSPConnection>::iterator getConnectionIterFromInput(const std::string& toId, const std::string& inPort)
  {
    DSPConnection conn;
    conn.toNodeId = toId;
    conn.inputPort = inPort;
    return std::find_if(connections.begin(), connections.end(), [&](DSPConnection elem) { return matchInputOnly(elem, conn); });
  }

  DSPConnection& getConnectionFromInput(const std::string& toId, const std::string& inPort) {
    return *getConnectionIterFromInput(toId, inPort);
  }

  bool connectionExists(const std::string& fromId, const std::string& outPort, const std::string& toId, const std::string& inPort)
  {
    return getConnectionIter(fromId, outPort, toId, inPort) != connections.end();
  }

  bool connectionExists(std::vector<DSPConnection>::iterator it) { return it != connections.end();
  }

  void eraseConnector(const std::string& fromId, const std::string& outPort, const std::string& toId, const std::string& inPort)
  {
    connections.erase(getConnectionIter(fromId, outPort, toId, inPort));
  }

  void eraseConnector(std::vector<DSPConnection>::iterator it) { connections.erase(it);}

  //Returns an available node id (for example, if the id "filter" is already used, "filter2" should be returned)
  std::string getNewId(std::string startingId);

  //void print() const
  //{
  //  for (const auto& [id, node] : nodes)
  //  {
  //    std::cout << "Node " << id << " (inputs: ";
  //    for (const auto& p : node->inputPorts)
  //      std::cout << p << " ";
  //    std::cout << "| outputs: ";
  //    for (const auto& p : node->outputPorts)
  //      std::cout << p << " ";
  //    std::cout << ")\n";
  //  }
  //  for (const auto& c : connections)
  //  {
  //    std::cout << "Connection: " << c.fromNodeId << "." << c.outputPort << " -> " << c.toNodeId << "." << c.inputPort << "\n";
  //  }
  //}
};

class ObjectParam
{
public:
  enum class EParamType
  {
    kNumber,
    kOptions,
  };

  EParamType getType() { return type; }

  std::string getOption()
  {
    if (options.size() == 0)
    {
      return "";
    }
    int index = value * (float)(options.size() - 1);
    return options[index];
  }

  double getValue() { return value; }


  ObjectParam(const EParamType& type, double value)
  {
    this->type = type;
    this->value = value;
  }

  ObjectParam(const EParamType& type, std::vector<std::string> options, int startingIndex = 0)
  {
    this->type = type;
    this->options = options;
    value = (float)startingIndex / (float)(options.size() - 1);
  }

  ~ObjectParam() {}
  
private:
  double value;
  std::vector<std::string> options;
  EParamType type;
};

class DSPObject
{
public:
  DSPObject(const PlugState& plug, std::string name);
  ~DSPObject();

  void initDefaultGraph();
  DSPGraph& getGraph() { return graph;}

  bool getIsExpanded() { return expanded; }
  std::string getName() { return name; }
  

private:

  std::string name;
  PlugState plug_state;
  std::vector<ObjectParam*> params;
  bool expanded;
  bool isContainer;
  visage::Bounds edit_button_bounds;
  bool mouse_over_edit;
  DSPGraph graph;
};