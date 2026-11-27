#include <stddef.h>

#include "ui.h"

#include "window.h"

static const int StartWinHeight = 1280;
static const int StartWinWidth = 960;

static sb_window_t *window;
static ui_state_t ui_state;

/**
 * @brief Draws the active UI screen to the window canvas.
 * @param canvas Canvas supplied by the window driver.
 * @param userdata Pointer to the UI state.
 * @returns None.
 */
static void ui_draw(sb_canvas_t *canvas, void *userdata)
{
    ui_state_t *state = (ui_state_t *)userdata;
    const sb_color_t background = {0, 0, 0};

    if (!canvas || !state) {
        return;
    }

    switch (state->screen) {
        case WIN_MAIN_MENU:
            sb_canvas_clear(canvas, background);
            break;
        case WIN_POWER_SUPPLY_MENU:
            sb_canvas_clear(canvas, background);
            break;
        case WIN_SETTINGS_MENU:
            sb_canvas_clear(canvas, background);
            break;
        default:
            sb_canvas_clear(canvas, background);
            break;
    }

    state->redrawscreen = false;
}

/**
 * @brief Applies keyboard input to the UI state machine.
 * @param input Input event translated by the window driver.
 * @param userdata Pointer to the UI state.
 * @returns None.
 */
static void ui_handle_input(const sb_window_input_t *input, void *userdata)
{
    ui_state_t *state = (ui_state_t *)userdata;
    if (!input || !state) {
        return;
    }

    AppState next_screen = state->screen;
    switch (state->screen) {
        case WIN_MAIN_MENU:
            if (input->key == SB_KEY_1) {
                next_screen = WIN_POWER_SUPPLY_MENU;
            } else if (input->key == SB_KEY_2) {
                next_screen = WIN_SETTINGS_MENU;
            }
            break;
        case WIN_POWER_SUPPLY_MENU:
        case WIN_SETTINGS_MENU:
            if (input->key == SB_KEY_ESCAPE) {
                next_screen = WIN_MAIN_MENU;
            }
            break;
        default:
            next_screen = WIN_MAIN_MENU;
            break;
    }

    if (next_screen != state->screen) {
        state->screen = next_screen;
        state->redrawscreen = true;
        sb_window_request_redraw(window);
    }
}

/**
 * @brief Creates the window and initializes the UI state.
 * @returns True if initialization succeeds; otherwise false.
 */
bool ui_create_window(void)
{
    if (window) {
        return true;
    }

    ui_state.screen = WIN_MAIN_MENU;
    ui_state.redrawscreen = true;
    window = sb_window_create(StartWinWidth, StartWinHeight, ui_draw, &ui_state);
    if (!window) {
        return false;
    }

    sb_window_set_input_callback(window, ui_handle_input, &ui_state);
    sb_window_request_redraw(window);
    return true;
}

/**
 * @brief Processes pending window events.
 * @returns True while the window remains open; otherwise false.
 */
bool ui_poll(void)
{
    return window && sb_window_poll(window);
}

/**
 * @brief Shuts down the UI and releases its window.
 * @returns None.
 */
void ui_destroy(void)
{
    if (window) {
        sb_window_destroy(window);
        window = NULL;
    }
}
