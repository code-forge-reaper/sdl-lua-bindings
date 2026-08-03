#pragma once
#include "../libs/lua_ffi.hpp"
#include <SDL3/SDL.h>
struct Win {
  SDL_Window *window;
  SDL_Renderer *render;
};
lfn Win_new(lua_State *l);
lfn Win_flip(lua_State *l);
lfn Win_poll(lua_State *l);
lfn Win_del(lua_State *l);

#ifdef WINDOW_SETUP
lfn Win_new(lua_State *l) {
  Win *self = new Win;
  const char *str = luaL_checkstring(l, 1);
  int w = luaL_checkinteger(l, 2);
  int h = luaL_checkinteger(l, 3);
  self->window = SDL_CreateWindow(str, w, h, 0);
  self->render = SDL_CreateRenderer(self->window, NULL);
  // pushPtr<Win>(l, self);
  pushPtrWithMeta<Win>(l, self, "Win", false);

  return 1;
}

// window:flip()
lfn Win_flip(lua_State *l) {
  Win *self = getPtr<Win>(l, 1, "Win");
  SDL_RenderPresent(self->render);
  return 0;
}

lfn Win_poll(lua_State *l) {
  Win *self = getPtr<Win>(l, 1, "Win");
  lua_newtable(l);
  SDL_Event ev;
  int index = 1;
  while (SDL_PollEvent(&ev)) {
    lua_newtable(l);
    if (ev.type == SDL_EVENT_QUIT) {
      LUA_DEF("type", string, "quit", l);
    } else if (ev.type ==
               SDL_EVENT_KEY_DOWN) { // i could just reuse the key logic from
                                     // luaopen_sdl, but like, that would make
                                     // this way too long
      LUA_DEF("type", string, "key_down", l);
      LUA_DEF("key", number, ev.key.key, l);
    } else if (ev.type == SDL_EVENT_KEY_UP) {
      LUA_DEF("type", string, "key_up", l);
      LUA_DEF("key", number, ev.key.key, l);
    }
    lua_rawseti(l, -2, index++); // add event to the table
  }
  return 1;
}

lfn Win_del(lua_State *l) {
  Win *self = getPtr<Win>(l, 1, "Win");
  SDL_DestroyRenderer(self->render);
  SDL_DestroyWindow(self->window);
  delete self;
  return 0;
}

LUA_CLASS(Win, "Win", {"flip", Win_flip}, {"poll", Win_poll}, {"__gc", Win_del})
#endif // WINDOW_SETUP
