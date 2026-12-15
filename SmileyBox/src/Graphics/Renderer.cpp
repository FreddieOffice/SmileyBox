#include <Graphics/Renderer.hpp>

namespace sbmx {
	void setPixel(int x, int y, Color color) {
		SetPixel(Core::dc, x, y, RGB(color.r, color.g, color.b));
	}

	Color getPixel(int x, int y) {
		COLORREF colorref = GetPixel(Core::dc, x, y);
		Color pixel = Color(0, 0, 0);

		pixel.r = GetRValue(colorref);
		pixel.g = GetGValue(colorref);
		pixel.b = GetBValue(colorref);

		return pixel;
	}

	void drawLineTo(int x0, int y0, int x1, int y1, Color color) {
		int dx, dy, x, y, d, s1, s2, swap = 0, temp;

		dx = abs(x1 - x0);
		dy = abs(y1 - y0);
		s1 = smileybox_sign(x1 - x0);
		s2 = smileybox_sign(y1 - y0);

		if (dy > dx)
		{
			temp = dx;
			dx = dy;
			dy = temp;
			swap = 1;
		}

		d = 2 * dy - dx;
		x = x1;
		y = y1;

		int i;
		for (i = 1; i <= dx; i++)
		{
			setPixel(x, y, color);

			while (d >= 0)
			{
				if (swap)
					x = x + s1;
				else
				{
					y = y + s2;
					d = d - 2 * dx;
				}
			}
			if (swap)
				y = y + s2;
			else
				x = x + s1;
			d = d + 2 * dy;
		}
	};

	void fillRectangle(int x, int y, int width, int height, Color color) {
		for (int w = 1; w <= width; w++) {
			for (int h = 1; h <= height; h++) {
				setPixel(x-1 + w, y-1 + h, color);
			}
		}
	};

	void drawCircle(int x, int y, int radius, Color color) {
		for (int y2 = -radius; y2 <= radius; y2++) {
			for (int x2 = -radius; x2 <= radius; x2++) {
				if (x2 * x2 + y2 * y2 > radius * radius - radius && x2 * x2 + y2 * y2 < radius * radius + radius) {
					setPixel(x + x2, y + y2, color);
				}
			}
		}
	};

	void fillCircle(int x, int y, int radius, Color color) {
		for (int y2 = -radius; y2 <= radius; y2++) {
			for (int x2 = -radius; x2 <= radius; x2++) {
				if (x2 * x2 + y2 * y2 < radius * radius + radius) {
					setPixel(x + x2, y + y2, color);
				}
			}
		}
	}
}