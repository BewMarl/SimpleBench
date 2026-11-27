
#ifndef UI_H
#define UI_H

#include <windows.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct {
    HWND hwnd;
    HINSTANCE hinstance;
    bool should_close;
} sb_window_t;


bool sb_window_create(sb_window_t* win, int width, int height);
bool sb_window_poll(sb_window_t* win);
void sb_window_destroy(sb_window_t* win);

#endif