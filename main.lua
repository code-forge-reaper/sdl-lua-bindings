require "sdl"

local win = Win.new("testing", 800, 600)
local drawer = Drawer.new(win)
local keyStates = {}


local running = true
local bg = { r = 0x2f, g = 0x2f, b = 0x2f, a = 255 }
local RED = { r = 255, g = 0, b = 0, a = 255 }
local pos = { x = 0, y = 0 }
while running do
	for _, event in ipairs(win:poll()) do
		if event.type == "quit" or (event.type == "key_down" and event.key == Keys.esc) then
			running = false
		elseif event.type == "key_down" then
			keyStates[event.key] = true
		elseif event.type == "key_up" then
			keyStates[event.key] = false
		end
	end
	local dt = SDL_FrameTime()
	if keyStates[Keys.w] then pos.y = pos.y - 200 * dt end
	if keyStates[Keys.s] then pos.y = pos.y + 200 * dt end

	if keyStates[Keys.a] then pos.x = pos.x - 200 * dt end
	if keyStates[Keys.d] then pos.x = pos.x + 200 * dt end

	drawer:clear(bg)

	drawer:rect(pos.x, pos.y, 10, 10, RED)

	win:flip()

	SDL_Delay(60)
end
