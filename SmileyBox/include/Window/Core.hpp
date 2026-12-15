#ifndef _CORE_HPP
#define _CORE_HPP

#include <Windows.h>
#include <Graphics/Color.hpp>

struct Core {
	static sbmx::Color clearColor;
	static int cw, ch, w, h; //clientwidth and clientheight, width and height
	static bool running;

	static HWND window;
	static HDC dc;
};

#endif // !_CORE_HPP