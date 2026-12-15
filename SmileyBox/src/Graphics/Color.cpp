#include <Graphics/Color.hpp>

namespace sbmx {
	Color::Color() {
		Color::r = 255;
		Color::g = 255;
		Color::b = 255;
	}

	Color::Color(int r, int g, int b) {
		Color::r = r;
		Color::g = g;
		Color::b = b;
	}

	Color::Color(unsigned int hex) {
		r = (hex >> 16) & 0xff;
		g = (hex >> 8) & 0xff;
		b = hex & 0xff;
	}
}