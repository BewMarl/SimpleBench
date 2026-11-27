#ifndef UI_H
#define UI_H

#include <stdbool.h>

typedef enum {
    WIN_MAIN_MENU = 0,
    WIN_POWER_SUPPLY_MENU,
    WIN_SETTINGS_MENU
} AppState;

typedef struct {
    AppState screen;
    bool redrawscreen;
} ui_state_t;

#ifdef __cplusplus
extern "C" {
#endif

bool ui_create_window(void);
bool ui_poll(void);
void ui_destroy(void);

#ifdef __cplusplus
}
#endif

#endif
