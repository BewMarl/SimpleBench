/**
 * @file ui.c
 * @author mob
 * @brief Minimal Win32 window wrapper for SimpleBench
 * @version 0.1
 * @date 2026-11-27
 *
 * @copyright Copyright (c) 2026
 */

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <stdbool.h>
#include <stdio.h>

#include "ui.h"

static const wchar_t WINDOW_NAME[] = L"SimpleBench";
static const wchar_t CLASS_NAME[]  = L"SimpleBenchWindow";


static LRESULT CALLBACK sb_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    sb_window_t* win = NULL;

    if (msg == WM_NCCREATE) {
        const CREATESTRUCTW* cs = (const CREATESTRUCTW*)lParam;
        win = (sb_window_t*)cs->lpCreateParams;
        if (win) {
            win->hwnd = hwnd;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)win);
        }
    } else {
        win = (sb_window_t*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    }

    switch (msg) 
    {
        case WM_CLOSE:
            if (win) 
            {
                win->should_close = true;
            }
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            if (win) 
            {
                win->hwnd = NULL;
                win->should_close = true;
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            }
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
}

bool sb_window_create(sb_window_t* win, int width, int height) {
    if (!win || width <= 0 || height <= 0) 
    {
        return false;
    }

    win->hwnd = NULL;
    win->hinstance = GetModuleHandleW(NULL);
    win->should_close = false;

    WNDCLASSEXW wc = {0};
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = sb_wnd_proc;
    wc.hInstance     = win->hinstance;
    wc.hCursor       = LoadCursorW(NULL, MAKEINTRESOURCEW(IDC_ARROW));
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = CLASS_NAME;

    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        return false;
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
        win->hinstance,
        win
    );

    if (!hwnd) {
        return false;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    return true;
}

bool sb_window_poll(sb_window_t* win) {
    if (!win) {
        return false;
    }

    MSG msg;
    while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) 
    {
        if (msg.message == WM_QUIT) 
        {
            win->should_close = true;
            return false;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return !win->should_close && (win->hwnd != NULL);
}

void sb_window_destroy(sb_window_t* win) 
{
    if (!win) 
    {
        return;
    }

    if (win->hwnd) 
    {
        HWND target = win->hwnd;
        win->hwnd = NULL;
        SetWindowLongPtrW(target, GWLP_USERDATA, 0);
        DestroyWindow(target);
    }

    win->should_close = true;
}