#ifndef UI_H
#define UI_H

#include <stdbool.h>

typedef enum {
    WIN_MAIN_MENU = 0,
    WIN_POWER_SUPPLY_MENU,
    WIN_SETTINGS_MENU
} AppState;

typedef struct {
    int screen;
    bool redrawscreen;
} ui_state_t;

bool ui_create_window(void);
bool ui_poll(void);
void ui_destroy(void);

#endif
