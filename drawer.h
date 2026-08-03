#pragma once
#include "../libs/lua_ffi.hpp"
#include "win.h"
#include <SDL3/SDL.h>

struct Drawer {
  SDL_Renderer *render;
};

lfn Drawer_new(lua_State *l);
lfn Drawer_clear(lua_State *l);
lfn Drawer_draw_rect(lua_State *l);
lfn Drawer_del(lua_State *l);

#ifdef DRAWER_SETUP
lfn Drawer_new(lua_State *l) {
  Win *win = getPtr<Win>(l, 1, "Win"); // first arg: the Win
  Drawer *d = new Drawer;
  d->render = win->render;
  pushPtrWithMeta<Drawer>(l, d, "Drawer", false);
  return 1;
}
SDL_Color getColor(lua_State *L, int index) {
  return {
      (Uint8)getArgInteger(L, "r", index), (Uint8)getArgInteger(L, "g", index),
      (Uint8)getArgInteger(L, "b", index), (Uint8)getArgInteger(L, "a", index)};
}

lfn Drawer_clear(lua_State *l) {
  Drawer *self = getPtr<Drawer>(l, 1, "Drawer");
  SDL_Color c = getColor(l, 2);
  SDL_SetRenderDrawColor(self->render, c.r, c.g, c.b, c.a);
  SDL_RenderClear(self->render);
  return 0;
}

lfn Drawer_draw_rect(lua_State *l) {
  Drawer *self = getPtr<Drawer>(l, 1, "Drawer");
  float x = luaL_checknumber(l, 2);
  float y = luaL_checknumber(l, 3);
  float w = luaL_checknumber(l, 4);
  float h = luaL_checknumber(l, 5);
  SDL_Color c = getColor(l, 6);

  SDL_SetRenderDrawColor(self->render, c.r, c.g, c.b, c.a);
  SDL_FRect r = {x, y, w, h};
  SDL_RenderFillRect(self->render, &r);
  return 0;
}

lfn Drawer_del(lua_State *l) {
  Drawer *self = getPtr<Drawer>(l, 1, "Drawer");
  // the renderer is owned by window, so we don't need to destroy it
  delete self;
  return 0;
}
LUA_CLASS(Drawer, "Drawer", {"clear", Drawer_clear}, {"rect", Drawer_draw_rect},
          {"__gc", Drawer_del})
#endif
