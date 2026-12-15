#include <Window/Window.hpp>

sbmx::Color Core::clearColor;
int Core::cw, Core::ch, Core::w, Core::h;
bool Core::running;
HWND Core::window;
HDC Core::dc;

// window procedure
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CLOSE:
        Core::running = false;
        break;
    case WM_DESTROY:
        Core::running = false;
        return 0;
    case WM_ERASEBKGND: {
        PAINTSTRUCT ps;
        BeginPaint(hwnd, &ps);
        FillRect((HDC)wParam, &ps.rcPaint, (HBRUSH)CreateSolidBrush(RGB(Core::clearColor.r, Core::clearColor.g, Core::clearColor.b)));
        EndPaint(hwnd, &ps);
    }break;
    case WM_SIZE:
        RECT rect;
        Core::cw = LOWORD(lParam);
        Core::ch = HIWORD(lParam);

        GetWindowRect(hwnd, &rect);
        Core::w = rect.right - rect.left;
        Core::h = rect.bottom - rect.top;
        break;
    default:
        break;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

namespace sbmx {

    Window::Window(const wchar_t* title, int x, int y, int width, int height)
    {
        this->title = title;
        this->x = x;
        this->y = y;
        this->width = width;
        this->height = height;
    }

    bool Window::init() {
        // create window class
        WNDCLASS wc = { 0 };

        // config
        wc.hInstance = NULL;
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
        wc.lpszClassName = title;
        wc.lpfnWndProc = WndProc;
        wc.style = CS_HREDRAW | CS_VREDRAW;

        // check if the window class registered successfully
        if (!RegisterClass(&wc)) {
            return false;
        }

        DWORD dwStyle = WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME ^ WS_MAXIMIZEBOX | WS_VISIBLE;

        RECT rect;
        rect.left = x;
        rect.top = y;
        rect.right = rect.left + width;
        rect.bottom = rect.top + height;

        AdjustWindowRect(&rect, dwStyle, FALSE);

        window = CreateWindow(title, title, dwStyle, x, y, rect.right - rect.left, rect.bottom - rect.top, NULL, NULL, NULL, this);

        // check if the window was created successfully
        if (!window) {
            return false;
        }
        Core::window = window;
        dc = GetDC(window);
        Core::dc = dc;
        // client size
        GetClientRect(window, &rect);
        Core::cw = rect.right - rect.left;
        Core::ch = rect.bottom - rect.top;

        GetWindowRect(window, &rect);
        Core::w = rect.right - rect.left;
        Core::h = rect.bottom - rect.top;

        //ShowWindow(window, SW_SHOW);
        //UpdateWindow(window);

        Core::running = true;
        return true;
    }

    void Window::update() {
        MSG msg;

        if (PeekMessage(&msg, window, NULL, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    void Window::release() {
        // delete class objects
        ReleaseDC(window, dc);
        DeleteDC(dc);

        // delete core objects
        ReleaseDC(Core::window, Core::dc);
        DeleteDC(Core::dc);
    }

    void Window::setClearColor(Color color) {
        Core::clearColor = color;
    }

    void Window::setTitle(const wchar_t* title) {
        SetWindowText(window, title);
        this->title = title;
    }

    bool Window::isRunning() {
        return Core::running;
    }

    int Window::getWidth() {
        return Core::w;
    }

    int Window::getHeight() {
        return Core::h;
    }

    int Window::getClientWidth() {
        return Core::cw;
    }

    int Window::getClientHeight() {
        return Core::ch;
    }

    const wchar_t* Window::getTitle() {
        return title;
    }
}