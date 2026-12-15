#ifndef _COLOR_HPP
#define _COLOR_HPP

namespace sbmx {
	struct Color {
		int r; // red value
		int g; // green value
		int b; // blue value

		// default color (white) constructor
		Color();

		// rgb color constructor
		Color(int r, int g, int b);

		// hex color constructor
		Color(unsigned int hex);
	};

	// some common colors

	static Color Black = Color(0, 0, 0);
	static Color Red = Color(255, 0, 0);
	static Color Green = Color(0, 255, 0);
	static Color Blue = Color(0, 0, 255);
	static Color Yellow = Color(255, 255, 0);
	static Color Cyan = Color(0, 255, 255);
	static Color Magenta = Color(255, 0, 255);
	static Color Gray = Color(128, 128, 128);
	static Color White = Color(255, 255, 255);
}

#endif // !_COLOR_HPP
