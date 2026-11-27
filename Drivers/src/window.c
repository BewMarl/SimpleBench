#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "window.h"

struct sb_window {
    HWND hwnd;
    HINSTANCE hinstance;
    bool should_close;
    sb_window_draw_callback draw_callback;
    void *userdata;
};

struct sb_canvas {
    HDC device_context;
    RECT client_area;
};

static const wchar_t WINDOW_NAME[] = L"SimpleBench";
static const wchar_t CLASS_NAME[] = L"SimpleBenchWindow";

/**
 * @brief Handles native messages for the SimpleBench window.
 * @param hwnd Handle of the window receiving the message.
 * @param message Native message identifier.
 * @param wparam First message-specific parameter.
 * @param lparam Second message-specific parameter.
 * @returns Result of handling the message.
 */
static LRESULT CALLBACK sb_wnd_proc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    sb_window_t *window = NULL;

    if (message == WM_NCCREATE) {
        const CREATESTRUCTW *create_info = (const CREATESTRUCTW *)lparam;
        window = (sb_window_t *)create_info->lpCreateParams;
        if (window) {
            window->hwnd = hwnd;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)window);
        }
    } else {
        window = (sb_window_t *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    }

    switch (message) {
        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT paint;
            struct sb_canvas canvas;
            canvas.device_context = BeginPaint(hwnd, &paint);
            GetClientRect(hwnd, &canvas.client_area);
            if (window && window->draw_callback) {
                window->draw_callback(&canvas, window->userdata);
            }
            EndPaint(hwnd, &paint);
            return 0;
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            if (window) {
                window->hwnd = NULL;
                window->should_close = true;
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            }
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(hwnd, message, wparam, lparam);
    }
}

/**
 * @brief Creates and displays a native window.
 * @param width Initial window width in pixels.
 * @param height Initial window height in pixels.
 * @param draw_callback Callback used to draw the window contents.
 * @param userdata Data passed to the draw callback.
 * @returns Pointer to the created window, or NULL if creation fails.
 */
sb_window_t *sb_window_create(
    int width,
    int height,
    sb_window_draw_callback draw_callback,
    void *userdata
)
{
    if (width <= 0 || height <= 0 || !draw_callback) {
        return NULL;
    }

    sb_window_t *window = (sb_window_t *)calloc(1, sizeof(*window));
    if (!window) {
        return NULL;
    }

    window->hinstance = GetModuleHandleW(NULL);
    window->draw_callback = draw_callback;
    window->userdata = userdata;

    WNDCLASSEXW window_class = {0};
    window_class.cbSize = sizeof(window_class);
    window_class.lpfnWndProc = sb_wnd_proc;
    window_class.hInstance = window->hinstance;
    window_class.hCursor = LoadCursorW(NULL, MAKEINTRESOURCEW(IDC_ARROW));
    window_class.lpszClassName = CLASS_NAME;

    if (!RegisterClassExW(&window_class) &&
        GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        free(window);
        return NULL;
    }

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        WINDOW_NAME,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        width,
        height,
        NULL,
        NULL,
        window->hinstance,
        window
    );

    if (!hwnd) {
        free(window);
        return NULL;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    return window;
}

/**
 * @brief Processes native window events.
 * @param window Window whose events are processed.
 * @returns True while the window remains open; otherwise false.
 */
bool sb_window_poll(sb_window_t *window)
{
    if (!window) {
        return false;
    }

    MSG message;
    while (PeekMessageW(&message, NULL, 0, 0, PM_REMOVE)) {
        if (message.message == WM_QUIT) {
            window->should_close = true;
            return false;
        }
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    if (window->should_close || !window->hwnd) {
        return false;
    }

    WaitMessage();
    return !window->should_close && window->hwnd != NULL;
}

/**
 * @brief Marks the window for repainting.
 * @param window Window to repaint.
 * @returns None.
 */
void sb_window_request_redraw(sb_window_t *window)
{
    if (window && window->hwnd) {
        InvalidateRect(window->hwnd, NULL, FALSE);
    }
}

/**
 * @brief Destroys a window and releases its resources.
 * @param window Window to destroy; NULL is ignored.
 * @returns None.
 */
void sb_window_destroy(sb_window_t *window)
{
    if (!window) {
        return;
    }

    if (window->hwnd) {
        HWND hwnd = window->hwnd;
        window->hwnd = NULL;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        DestroyWindow(hwnd);
    }

    free(window);
}

/**
 * @brief Fills the canvas with a solid color.
 * @param canvas Canvas to clear.
 * @param color Fill color.
 * @returns None.
 */
void sb_canvas_clear(sb_canvas_t *canvas, sb_color_t color)
{
    if (!canvas) {
        return;
    }

    HBRUSH brush = CreateSolidBrush(RGB(color.red, color.green, color.blue));
    if (brush) {
        FillRect(canvas->device_context, &canvas->client_area, brush);
        DeleteObject(brush);
    }
}

/**
 * @brief Draws text on the canvas.
 * @param canvas Canvas to draw on.
 * @param text Text to draw.
 * @param x Horizontal position in pixels.
 * @param y Vertical position in pixels.
 * @param font_size Font height in pixels.
 * @param color Text color.
 * @returns None.
 */
void sb_canvas_draw_text(
    sb_canvas_t *canvas,
    const char *text,
    int x,
    int y,
    int font_size,
    sb_color_t color
)
{
    if (!canvas || !text || font_size <= 0) {
        return;
    }

    HFONT font = CreateFontA(
        font_size, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI"
    );
    if (!font) {
        return;
    }

    HGDIOBJ previous_font = SelectObject(canvas->device_context, font);
    SetBkMode(canvas->device_context, TRANSPARENT);
    SetTextColor(canvas->device_context, RGB(color.red, color.green, color.blue));
    TextOutA(canvas->device_context, x, y, text, (int)strlen(text));
    SelectObject(canvas->device_context, previous_font);
    DeleteObject(font);
}
