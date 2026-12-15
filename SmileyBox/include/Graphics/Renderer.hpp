#ifndef _RENDERER_HPP
#define _RENDERER_HPP

#include <cmath>

#include <Window/Core.hpp>
#include <Graphics/Color.hpp>

// drawing line algorithms: https://github.com/JesusHF/bresenham/blob/master/src/main.cpp, https://stackoverflow.com/a/5559927
// drawing circle algorithms: https://stackoverflow.com/a/1237519

#define smileybox_sign(x) ((x > 0) ? 1 : ((x < 0) ? -1 : 0))

// this header is just drawing functions

namespace sbmx {
	// sets a pixel at specified coordinates
	void setPixel(int x, int y, Color color);
	// returns the color of an pixel at specified coordinates
	Color getPixel(int x, int y);

	// draws a line from point a to point b
	void drawLineTo(int x0, int y0, int x1, int y1, Color color);

	// draws a filled in rectangle
	void fillRectangle(int x, int y, int width, int height, Color color);

	// draws the outline of a circle
	void drawCircle(int x, int y, int radius, Color color);
	// draws a filled in circle
	void fillCircle(int x, int y, int radius, Color color);
};

#endif // !_RENDERER_HPP
