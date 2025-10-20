#include "Scripting.h"

PlugInterpreter::PlugInterpreter() {
  lua_state = luaL_newstate();
}

PlugInterpreter::~PlugInterpreter() { lua_close(lua_state); }

void PlugInterpreter::run(std::string str) { luaL_dostring(lua_state, str.c_str()); }