#include <Window/Window.hpp>
#include <Window/Input.hpp>
#include <Graphics/Renderer.hpp>

#include <iostream>
#include <time.h>
#include <string>

const int width = 512;
const int height = 512;

const int mapX = 8;
const int mapY = 8;
//int mapSize = mapSizeX * mapSizeY;
int map[mapY][mapX];

// generates the map
void genMap() {
	// generate the walls
	for (int x = 0; x < mapX; x++) {
		map[0][x] = 1;
		map[mapY-1][x] = 1;
	}
	for (int y = 0; y < mapY; y++) {
		map[y][0] = 1;
		map[y][mapX - 1] = 1;
	}
}

// draws the map in 2d
void drawMap2D(int rectSize) {
	int xo = 0;
	int yo = 0;
	for (int y = 0; y < mapY; y++) {
		for (int x = 0; x < mapX; x++) {
			if (map[y][x] == 1) {
				sbmx::fillRectangle(xo, yo, rectSize, rectSize, sbmx::Color(166, 166, 166));
			}
			xo += rectSize;
		}
		xo = 0;
		yo += rectSize;
	}
}

void drawPlayer(int x, int y) {
	sbmx::fillCircle(x, y, 20, sbmx::Gray);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR lpCmdLine, int nShowCmd) {
	srand(time(nullptr));
	sbmx::Window win(L"Demo", 100, 100, width, height);
	sbmx::Color clearColor = sbmx::Yellow;
	win.setClearColor(clearColor);
	win.init();

	//int w = win.getClientWidth();
	//int h = win.getClientHeight();

	int rects = 64;
	bool drawMap = true;
	bool drawPlr = true;

	bool touchingWallF = false;
	bool touchingWallB = false;
	bool touchingWallL = false;
	bool touchingWallR = false;

	int playerX = 200;
	int playerY = 200;

	genMap();

	std::wstring ws;

	while (win.isRunning()) {
		ws = L"Player X: ";
		ws += std::to_wstring(playerX);
		ws += L" Player Y: ";
		ws += std::to_wstring(playerY);
		win.setTitle(ws.c_str());
		// player movement
		if (sbmx::IsKeyPressed(KEY_W) && touchingWallF == false) {
			playerY -= 1;
			sbmx::fillCircle(playerX, playerY, 21, clearColor);
			drawPlr = true;
		}
		if (sbmx::IsKeyPressed(KEY_A) && touchingWallL == false) {
			playerX -= 1;
			sbmx::fillCircle(playerX, playerY, 21, clearColor);
			drawPlr = true;
		}
		if (sbmx::IsKeyPressed(KEY_S) && touchingWallB == false) {
			playerY += 1;
			sbmx::fillCircle(playerX, playerY, 21, clearColor);
			drawPlr = true;
		}
		if (sbmx::IsKeyPressed(KEY_D) && touchingWallR == false) {
			playerX += 1;
			sbmx::fillCircle(playerX, playerY, 21, clearColor);
			drawPlr = true;
		}
		// collision checks
		if (playerY <= 85) {
			touchingWallF = true;
		}
		else {
			touchingWallF = false;
		}

		if (playerX <= 85) {
			touchingWallL = true;
		}
		else {
			touchingWallL = false;
		}

		if (playerY > 425) {
			touchingWallB = true;
		}
		else {
			touchingWallB = false;
		}

		if (playerX > 425) {
			touchingWallR = true;
		}
		else {
			touchingWallR = false;
		}

		// on window resize
		//if (win.getClientWidth() != w || win.getClientHeight() != h) {
			//w = win.getClientWidth();
			//h = win.getClientHeight();
			//drawMap = true;
			//genMap();
		//}
		// on draw
		if (drawMap == true) {
			drawMap2D(rects);
			drawMap = false;
		}
		if (drawPlr == true) {
			drawPlayer(playerX, playerY);
			drawPlr = false;
		}
		win.update();
	}

	// release
	win.release();
}

/*#include <Window/Window.hpp>
#include <Window/Input.hpp>
#include <Graphics/Renderer.hpp>

#include <Windows.h>
#include <iostream>
#include <time.h>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>
#define _USE_MATH_DEFINES
#include <math.h>

void HSVtoRGB(float H, float S, float V, float& R, float& G, float& B) {
	float C = V * S;
	float X = C * (1 - abs(fmod(H / 60.0, 2) - 1));
	float m = V - C;

	if (H < 60) { R = C; G = X; B = 0; }
	else if (H < 120) { R = X; G = C; B = 0; }
	else if (H < 180) { R = 0; G = C; B = X; }
	else if (H < 240) { R = 0; G = X; B = C; }
	else if (H < 300) { R = X; G = 0; B = C; }
	else { R = C; G = 0; B = X; }

	R += m; G += m; B += m;
}

double map(double x) {
	//return n / (x + 1);
	//return 1.0 / (x * 2);
	//return cos(x);

	double base = x - floor(x); // keep fractional part for base mapping to [0,1)
	double noise = (sin(x * 12.9898 + 78.233) * 43758.5453);
	noise = noise - floor(noise); // fractional part, gives pseudo-random noise in [0,1)
	// Mix base and noise gently
	return fmod(base + 0.3 * noise, 1.0);
}

const int width = 512; //1024;
const int height = 512; //640;

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR lpCmdLine, int nShowCmd) {
	srand(time(nullptr));
	sbmx::Window win(L"Demo", 100, 100, width, height);
	sbmx::Color clearColor = sbmx::Black;
	win.setClearColor(clearColor);
	win.init();

	int x = 0;
	int y = 0;
	int cycles = 1;

	float r, g, b;
	
	int squareWH = 1;

	while (win.isRunning()) {
		double num = sqrt(exp(log(x*y)))*cycles;
		HSVtoRGB(map(num) * 360.0f, 1.0f, 1.0f, r, g, b);

		//sbmx::fillRectangle(x, y, squareWH, squareWH, sbmx::Color(floor(map(r) * 255.0f), floor(map(g) * 255.0f), floor(map(b) * 255.0f)));
		sbmx::fillRectangle(x, y, squareWH, squareWH, sbmx::Color(floor(r * 255.0f), floor(g * 255.0f), floor(b * 255.0f)));

		x += squareWH;

		if (x >= width) {
			x = 0;
			y += squareWH;
		}

		if (y >= height) {
			y = 0;
			cycles += 1;
		}

		std::wstringstream wss;
		wss << std::fixed << std::setprecision(std::numeric_limits<double>::max_exponent10) << sqrt(f(x/64));
		std::wstring wstr = wss.str();
		const wchar_t* wcstr = wstr.c_str();
		win.setTitle(wcstr);

		//Sleep(1);

		win.update();
	}

	win.release();
}*/