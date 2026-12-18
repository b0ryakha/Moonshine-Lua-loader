---@meta

---@class (exact) Vector2
---@field x number
---@field y number
---@operator add(Vector2 | number): Vector2
---@operator sub(Vector2 | number): Vector2
---@operator mul(Vector2 | number): Vector2
---@operator div(Vector2 | number): Vector2
---@operator len: integer
Vector2 = {}

---@param x number
---@param y number
---@nodiscard
---@return Vector2
function Vector2:new(x, y) end

---@nodiscard
---@return Vector2
function Vector2:copy() end


---@class (exact) Color
---@field r integer
---@field g integer
---@field b integer
---@field a integer
Color = {}

---@param r integer
---@param g integer
---@param b integer
---@param a? integer default = 255
---@nodiscard
---@return Color
function Color:new(r, g, b, a) end

---@param hex string
---@nodiscard
---@return Color
function Color:new(hex) end

---@nodiscard
---@return Color
function Color:copy() end

---@nodiscard
---@return integer, integer, integer, integer
function Color:unpack() end

---@nodiscard
---@return string
function Color:to_hex() end


---@class (exact) Font
Font = {}

---@nodiscard
---@return Font
---@param name string
---@param size integer
---@param style? string default = "r"
function Font:new(name, size, style) end

---@nodiscard
---@return Font
function Font:copy() end

---@nodiscard
---@return string
function Font:get_family() end

---@nodiscard
---@return integer
function Font:get_size() end

---@nodiscard
---@return string
function Font:get_style() end

---@param symbol string -> symbol
---@nodiscard
---@return Vector2
function Font:get_bounds(symbol) end


---@class (exact) Sprite
Sprite = {}

---@param path string
---@param w integer
---@param h integer
---@param t_x? integer default = nil
---@param t_y? integer default = nil
---@param t_w? integer default = w
---@param t_h? integer default = h
---@nodiscard
---@return Sprite
function Sprite:new(path, w, h, t_x, t_y, t_w, t_h) end

---@nodiscard
---@return Sprite
function Sprite:copy() end

---@param color Color
function Sprite:set_color(color) end

---@nodiscard
---@return Color
function Sprite:get_color() end

---@param x integer
---@param y integer
function Sprite:set_pos(x, y) end

---@nodiscard
---@return Vector2
function Sprite:get_pos() end

---@param angle number [0 - 360]
function Sprite:set_rotation(angle) end

---@nodiscard
---@return number
function Sprite:get_rotation() end

---@param x_factor number
---@param y_factor number
function Sprite:set_scale(x_factor, y_factor) end

---@nodiscard
---@return Vector2
function Sprite:get_scale() end

---@param x number
---@param y number
function Sprite:set_origin(x, y) end

---@nodiscard
---@return Vector2
function Sprite:get_origin() end

---@param w integer
---@param h integer
function Sprite:set_size(w, h) end

---@nodiscard
---@return Vector2
function Sprite:get_size() end

---@param x integer
---@param y integer
---@param w integer
---@param h integer
function Sprite:set_rect(x, y, w, h) end

---@nodiscard
---@return number, number, number, number
function Sprite:get_rect() end

---@param x_factor number
---@param y_factor number
function Sprite:scale(x_factor, y_factor) end

---@param angle number [0 - 360]
function Sprite:rotate(angle) end

---@param x_offset number
---@param y_offset number
function Sprite:move(x_offset, y_offset) end


---@class (exact) Sound
Sound = {}

---@nodiscard
---@return Sound
---@param path string
---@param volume integer [0 - 100]
---@param is_repeat? boolean default = false
function Sound:new(path, volume, is_repeat) end

---@nodiscard
---@return Sound
function Sound:copy() end

---@param is_reset? boolean default = false
function Sound:play(is_reset) end

function Sound:stop() end

---@nodiscard
---@return string
function Sound:get_path() end

---@param volume integer [0 - 100]
function Sound:set_volume(volume) end

---@nodiscard
---@return integer
function Sound:get_volume() end

---@param is_repeat boolean
function Sound:set_loop(is_repeat) end

---@nodiscard
---@return boolean
function Sound:get_loop() end

---@nodiscard
---@return boolean
function Sound:is_play() end


---@class (exact) View
View = {}

---@nodiscard
---@return View
---@param x? integer default = nil
---@param y? integer default = nil
---@param w? integer default = nil
---@param h? integer default = nil
function View:new(x, y, w, h) end

---@nodiscard
---@return View
function View:copy() end

function View:active() end

---@param x integer
---@param y integer
---@param w integer
---@param h integer
function View:set_port(x, y, w, h) end

---@param x integer
---@param y integer
function View:set_center(x, y) end

---@nodiscard
---@return Vector2
function View:get_size() end

---@param w integer
---@param h integer
function View:set_size(w, h) end

---@param zoom_factor number
function View:set_zoom(zoom_factor) end

---@nodiscard
---@return integer
function View:get_rotation() end

---@param angle number [0 - 360]
function View:set_rotation(angle) end


window = {}

---@enum styles
styles = {
	Default = 0,
	Fullscreen = 0,
	Borderless = 0,
	Fixed = 0
}

---@param is_visible boolean
function window.set_visible(is_visible) end

---@nodiscard
---@return boolean
function window.is_open() end

function window.display() end

---@param color? Color default = Color:new(0, 0, 0) aka black
function window.clear(color) end

function window.close() end

---@param path string
---@param x? integer default = nil
---@param y? integer default = nil
---@param w? integer default = window.get_size().x
---@param h? integer default = window.get_size().y
function window.capture(path, x, y, w, h) end

---@nodiscard
---@return Vector2
function window.get_size() end

---@param w integer
---@param h integer
function window.set_size(w, h) end

---@nodiscard
---@return Vector2
function window.get_pos() end

---@param x integer
---@param y integer
function window.set_pos(x, y) end

---@param title string
function window.set_title(title) end

---@param state boolean
function window.set_vsync(state) end

---@param fps_max integer
function window.set_frame_limit(fps_max) end

---@param milliseconds integer
function window.sleep(milliseconds) end

function window.await() end

---@param icon Sprite
function window.set_icon(icon) end

---@param style_code styles
function window.set_style(style_code) end

function window.minimize() end

function window.maximize() end


render = {}

---@param x number
---@param y number
---@param font Font
---@param text string
---@param color Color
function render.text(x, y, font, text, color) end

---@param sprite Sprite
function render.sprite(sprite) end

---@param font Font
---@param text string
---@nodiscard
---@return Vector2
function render.measure_text(font, text) end

---@param x number
---@param y number
---@param width number
---@param height number
---@param color Color
---@param rounding? number [0 - 100], default = 0
function render.rectangle(x, y, width, height, color, rounding) end

---@param x number
---@param y number
---@param width number
---@param height number
---@param thickness number
---@param color Color
---@param rounding? number [0 - 100], default = 0
function render.outline_rectangle(x, y, width, height, thickness, color, rounding) end

---@param x number
---@param y number
---@param width number
---@param height number
---@param color1 Color
---@param color2 Color
---@param color3 Color
---@param color4 Color
function render.gradient(x, y, width, height, color1, color2, color3, color4) end

---@param x number
---@param y number
---@param radius number
---@param color Color
---@param thickness? number default = nil
---@param outlineColor? Color default = nil
function render.circle(x, y, radius, color, thickness, outlineColor) end

---@param x1 number
---@param y1 number
---@param x2 number
---@param y2 number
---@param thickness number
---@param color Color
function render.line(x1, y1, x2, y2, thickness, color) end

---@class (exact) Point
---@field pos Vector2
---@field color Color

---@param points table<integer, Point>
function render.polygon(points) end


globalvars = {}

---@nodiscard
---@return string
function globalvars.get_executable_path() end

---@nodiscard
---@return string
function globalvars.get_os_name() end

---@nodiscard
---@return table<integer, string>
function globalvars.get_args() end


cmath = {}

---@param min integer
---@param max integer
---@nodiscard
---@return integer
function cmath.rand_int(min, max) end

---@param min number
---@param max number
---@nodiscard
---@return number
function cmath.rand_double(min, max) end

---@param start_v number
---@param end_v number
---@param time number
---@nodiscard
---@return number
function cmath.lerp(start_v, end_v, time) end

---@nodiscard
---@return number
---@param number number
---@param lower number
---@param upper number
function cmath.clamp(number, lower, upper) end

---@param number number
---@nodiscard
---@return integer
function cmath.round(number) end


file = {}

---@nodiscard
---@return table<integer, string>
---@param path string
---@param line_number? integer default = file.line_count(path) aka all
function file.read(path, line_number) end

---@param path string
---@param content table<integer, string>
---@param is_rewrite? boolean default = false
function file.write(path, content, is_rewrite) end

---@param path string
---@param content string
---@param is_rewrite? boolean default = false
function file.write(path, content, is_rewrite) end

---@param input string
---@param output? string default = input .. " (copy)"
function file.copy(input, output) end

---@param path string to file | folder
function file.create(path) end

---@param path string to file | folder
function file.remove(path) end

---@param path string to file | folder
---@nodiscard
---@return boolean
function file.exists(path) end

---@param path string to file
---@nodiscard
---@return integer
function file.line_count(path) end

---@param path string to file
function file.clear(path) end

---@param path string to file | folder
---@param new_name string
function file.rename(path, new_name) end

---@param path string to folder
---@nodiscard
---@return table<integer, string>
function file.get_list(path) end


network = {}

---@param port integer
---@param socket_type 's' | 'c'
function network.bind(port, socket_type) end

function network.unbind() end

---Sends data to a specific client.
---@param ip string
---@param port integer
---@param packet table<integer, number | string | boolean>
function network.send(ip, port, packet) end

---Sends data to all binded clients.
---@param packet table<integer, number | string | boolean>
function network.send(packet) end

---@nodiscard
---@return table<integer, number | string | boolean> | nil
function network.receive() end

---@nodiscard
---@return string
function network.get_local_address() end


cursor = {}

---@enum cursors
cursors = {
	Arrow = 0,
	ArrowWait = 0,
	Wait = 0,
	Text = 0,
	Hand = 0,
	SizeHorizontal = 0,
	SizeVertical = 0,
	SizeTopLeftBottomRight = 0,
	SizeBottomLeftTopRight = 0,
	SizeLeft = 0,
	SizeRight = 0,
	SizeTop = 0,
	SizeBottom = 0,
	SizeTopLeft = 0,
	SizeTopRight = 0,
	SizeBottomLeft = 0,
	SizeBottomRight = 0,
	SizeAll = 0,
	Cross = 0,
	Help = 0,
	NotAllowed = 0
}

---@nodiscard
---@param regarding? boolean default = true
---@return Vector2
function cursor.get_pos(regarding) end

---@nodiscard
---@return boolean
function cursor.in_window() end

---@param x integer
---@param y integer
---@param w integer
---@param h integer
---@nodiscard
---@return boolean
function cursor.is_bound(x, y, w, h) end

---@param cursor cursors
function cursor.change_type(cursor) end


keyboard = {}

---@enum keys
keys = {
	A = 0,
	B = 0,
	C = 0,
	D = 0,
	E = 0,
	F = 0,
	G = 0,
	H = 0,
	I = 0,
	J = 0,
	K = 0,
	L = 0,
	M = 0,
	N = 0,
	O = 0,
	P = 0,
	Q = 0,
	R = 0,
	S = 0,
	T = 0,
	U = 0,
	V = 0,
	W = 0,
	X = 0,
	Y = 0,
	Z = 0,
	Num0 = 0,
	Num1 = 0,
	Num2 = 0,
	Num3 = 0,
	Num4 = 0,
	Num5 = 0,
	Num6 = 0,
	Num7 = 0,
	Num8 = 0,
	Num9 = 0,
	Escape = 0,
	LControl = 0,
	LShift = 0,
	LAlt = 0,
	LSystem = 0,
	RControl = 0,
	RShift = 0,
	RAlt = 0,
	RSystem = 0,
	Menu = 0,
	LBracket = 0,
	RBracket = 0,
	Semicolon = 0,
	Comma = 0,
	Period = 0,
	Quote = 0,
	Slash = 0,
	Backslash = 0,
	Tilde = 0,
	Equal = 0,
	Hyphen = 0,
	Space = 0,
	Enter = 0,
	Backspace = 0,
	Tab = 0,
	PageUp = 0,
	PageDown = 0,
	End = 0,
	Home = 0,
	Insert = 0,
	Delete = 0,
	Add = 0,
	Subtract = 0,
	Multiply = 0,
	Divide = 0,
	Left = 0,
	Right = 0,
	Up = 0,
	Down = 0,
	Numpad1 = 0,
	Numpad2 = 0,
	Numpad3 = 0,
	Numpad0 = 0,
	Numpad4 = 0,
	Numpad5 = 0,
	Numpad6 = 0,
	Numpad7 = 0,
	Numpad8 = 0,
	Numpad9 = 0,
	F1 = 0,
	F2 = 0,
	F3 = 0,
	F4 = 0,
	F5 = 0,
	F6 = 0,
	F7 = 0,
	F8 = 0,
	F9 = 0,
	F10 = 0,
	F11 = 0,
	F12 = 0,
	F13 = 0,
	F14 = 0,
	F15 = 0,
	Pause = 0
}

---@param return_symbol? boolean default = false
---@nodiscard
---@return keys | string -> key | symbol
function keyboard.get_pressed(return_symbol) end

---@param key? keys
---@nodiscard
---@return boolean | string -> boolean | symbol
function keyboard.is_pressed(key) end


mouse = {}

---@enum buttons
buttons = {
    Left = 0,
	Right = 0,
	Middle = 0,
	XButton1 = 0,
	XButton2 = 0
}

---@nodiscard
---@return integer
function mouse.get_pressed() end

---@param button buttons
---@nodiscard
---@return boolean
function mouse.is_pressed(button) end

---@nodiscard
---@return boolean
function mouse.is_scrolling_up() end

---@nodiscard
---@return boolean
function mouse.is_scrolling_down() end


hotreload = {}

---@nodiscard
---@return table<string, any>
function hotreload.get_state() end

---@param state table<string, any>
function hotreload.set_state(state) end

function hotreload.reload() end