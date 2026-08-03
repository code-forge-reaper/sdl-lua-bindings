#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_version.h>
#define CREATE_STRING_BUILDER
#include "../libs/lua_ffi.hpp"
#include "../libs/string_builder.h"
#define WINDOW_SETUP
#define DRAWER_SETUP
#include "drawer.h"
#include "win.h"
#include <SDL3/SDL.h>
#include <lua.h>

void update_delta(void);
lfn SD_Delay(lua_State *l) {
  int fps = luaL_checkinteger(l, 1);
  if (fps <= 0)
    fps = 1; // sanity check
  uint ms_per_frame = (uint)(1000.0f / fps);
  SDL_Delay(ms_per_frame);
  update_delta();
  return 0;
}

uint prev_tick = 0;
float delta = 0;
void update_delta(void) {
  uint now = SDL_GetTicks();
  delta = (now - prev_tick) / 1000.0f;
  prev_tick = now;
}
lfn SD_FrameTime(lua_State *l) {
  lua_pushnumber(l, delta);
  return 1;
}

extern "C" int luaopen_sdl(lua_State *l) {
  /* SDL_Init: SDL3
   *  returns true on success or false on failure;
   *  call SDL_GetError() for more information.*/
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    FPANIC("[sdl] %s", SDL_GetError());
  }
  register_Win(l);
  register_Drawer(l);
  LUA_BEGIN_TABLE(l)
  String_Builder *sb = sb_create(2);
  for (uint i = SDLK_A; i <= SDLK_Z; i++) {
    sb_appendf(sb, "%c", i); // one of the best uses for dynamic strings
    LUA_DEF_I(sb_to_string(sb), i, l);
    sb_reset(sb);
  }
  LUA_DEF_I("space", SDLK_SPACE, l);
  LUA_DEF_I("enter", SDLK_RETURN, l);
  LUA_DEF_I("esc", SDLK_ESCAPE, l);

  LUA_DEF_I("lctrl", SDLK_LCTRL, l);
  LUA_DEF_I("rctrl", SDLK_RCTRL, l);
  LUA_DEF_I("lshift", SDLK_LSHIFT, l);
  LUA_DEF_I("rshift", SDLK_RSHIFT, l);
  LUA_DEF_I("alt", SDLK_LALT, l);
  lua_setglobal(l, "Keys");
  sb_destroy(sb);
  // lua_pushcfunction(l, SD_Delay);
  // lua_setglobal(l, "SDL_Delay");
  LUA_DEF_G("SDL_Tick", cfunction, SD_Delay, l);
  LUA_DEF_G("SDL_FrameTime", cfunction, SD_FrameTime, l);
  atexit(SDL_Quit);

  return 0;
}
