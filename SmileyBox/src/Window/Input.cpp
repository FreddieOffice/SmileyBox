#include <Window/Input.hpp>

namespace sbmx {

	bool IsKeyPressed(int key) {
		/*if (GetAsyncKeyState(key) & 0x8000) {
			return true;
		}
		else {
			return false;
		}*/
		return (GetAsyncKeyState(key) & 0x8000);
	}

	void GetCursorPos(int* x, int* y) {
		POINT point;
		GetCursorPos(&point);
		ScreenToClient(Core::window, &point);
		
		*x = point.x;
		*y = point.y;
	}
}