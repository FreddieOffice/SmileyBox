#ifndef _WINDOW_HPP
#define _WINDOW_HPP

#include <Window/Core.hpp>
#include <Graphics/Color.hpp>

namespace sbmx {
    class Window {
    private:
        const wchar_t* title;
        int x, y;
        int width, height;

        HWND window = NULL;
        HDC dc = NULL;
    public:
        // window constructor
        Window(const wchar_t* title, int x, int y, int width, int height);

        Window(const Window&) = delete;
        Window& operator= (const Window&) = delete;

        // initialize the window
        bool init();

        // update
        void update();

        // called after finishing
        void release();

        // sets the background color (USE BEFORE INITIALIZING WINDOW)
        void setClearColor(Color color);

        // sets the window title
        void setTitle(const wchar_t* title);

        // returns if the window is running or not
        bool isRunning();

        // returns the full width of the window
        int getWidth();
        // returns the full width of the window
        int getHeight();

        // returns client width of the window
        int getClientWidth();
        // returns client height of the window
        int getClientHeight();

        // returns the title of the window
        const wchar_t* getTitle();
    };
}

#endif // !_WINDOW_HPP