test: sdl.so
	lua main.lua
sdl.so: main.cc *.h
	cc main.cc -o sdl.so -l SDL3 -l lua -l lua++ -shared -fPIC
