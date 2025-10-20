#include "DSPObject.h"
#include "assets/fonts/fonts.h"
#include "assets/svgs/svgs.h"
#include "PluginUI.h"

bool splitTrailingNumber(const std::string& s, std::string& outText, long long& outNumber)
{
  if (s.empty() || !std::isdigit(s.back()))
    return false; // no trailing digits

  // find where the run of digits at the end begins
  size_t i = s.size() - 1;
  while (i > 0 && std::isdigit(s[i - 1]))
  {
    --i;
  }

  outText = s.substr(0, i);
  outNumber = std::stoll(s.substr(i)); // convert the digit-part
  return true;
}



DSPObject::DSPObject(const PlugState& state, std::string name)
{
  this->name = name;
  params.resize(0);
  expanded = false;
  mouse_over_edit = false;
  plug_state = state;
}

DSPObject::~DSPObject()
{

  for (ObjectParam* param : params)
  {
    delete param;
  }
}

std::string DSPGraph::getNewId(std::string id)
{
  if (nodes.find(id) == nodes.end())
  {
    //ID does not exist, so we can return the id
    return id;
  }
  else
  {
    long long n = 1;
    std::string beginningId = id;
    bool hasTrailingNumber = splitTrailingNumber(id, beginningId, n);
    return getNewId(beginningId + std::to_string(n + 1));
    
  }
}

std::string DSPGraph::addNode(std::string id, std::vector<std::string> inputs, std::vector<std::string> outputs, float x, float y) {

  std::string nodeId = getNewId(id);
  nodes[nodeId] = std::make_unique<DSPNode>(nodeId, std::move(inputs), std::move(outputs), x, y);
  nodes[nodeId]->type = EDSPNodeType::kIntermediate;
  nodes[nodeId]->bounds = visage::Bounds(0, 0, 0, 0);
  return nodeId;
}

void DSPGraph::renameNode(std::string oldId, std::string newId)
{
  if (oldId == newId)
  {
    return;
  }

  if (!nodes[oldId]->canBeRenamed())
  {
    return;
  }

  //First determine the actual new id
  std::string renamedNewId = getNewId(newId);

  //Iterate through each connection and update any connections that use oldId
  for (auto& connection : connections)
  {
    if (connection.fromNodeId == oldId)
    {
      connection.fromNodeId == renamedNewId;
    }

    if (connection.toNodeId == oldId)
    {
      connection.toNodeId = renamedNewId;
    }
  }

  nodes[renamedNewId] = std::move(nodes[oldId]);
  nodes[renamedNewId]->id = renamedNewId;
  nodes.erase(oldId);
}





void DSPObject::initDefaultGraph()
{
  graph.addAudioInputNode("Input", {"outL", "outR"}, 0, 50);
  graph.addAudioOutputNode("Output", {"inL", "inR"}, 120, 50);

  graph.connect("Input", "outL", "Output", "inL");
  graph.connect("Input", "outR", "Output", "inR");

}


