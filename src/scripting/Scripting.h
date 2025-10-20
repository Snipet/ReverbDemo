#pragma once

extern "C" {
  #include "lua.h"
  #include "lualib.h"
  #include "lauxlib.h"
}

#include <string>

class PlugInterpreter
{
public:
  PlugInterpreter();
  ~PlugInterpreter();
  void run(std::string str);

private:
  lua_State* lua_state;
};