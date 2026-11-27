#include "ui.h"

#include "window.h"
#include <stddef.h>


static const int StartWinWidth = 960;
static const int StartWinLength = 960;



static sb_window_t *window;
static ui_state_t state;

/**
 * @brief Draws the current UI state to the window canvas.
 * @param canvas Canvas supplied by the window driver.
 * @param userdata Pointer to the UI state.
 * @returns None.
 */
static void ui_draw(sb_canvas_t *canvas, void *userdata)
{
    ui_state_t *ui = (ui_state_t *)userdata;
    const sb_color_t background = {240, 240, 240};

    sb_canvas_clear(canvas, background);
    ui->redrawscreen = false;
}

/**
 * @brief Initializes the UI and creates its window.
 * @param width Initial window width in pixels.
 * @param height Initial window height in pixels.
 * @returns True if initialization succeeds; otherwise false.
 */
bool ui_create_window(void)
{
    state.screen = WIN_MAIN_MENU;
    state.redrawscreen = true;
    window = sb_window_create(StartWinWidth, StartWinLength, ui_draw, &state);
    if (!window) {
        return false;
    }

    sb_window_request_redraw(window);
    return true;
}

/**
 * @brief Processes pending window events.
 * @returns True while the window remains open; otherwise false.
 */
bool ui_poll(void)
{
    return sb_window_poll(window);
}

/**
 * @brief Shuts down the UI and releases its window.
 * @returns None.
 */
void ui_destroy(void)
{
    sb_window_destroy(window);
    window = NULL;
}
