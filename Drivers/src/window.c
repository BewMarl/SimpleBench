#include <SDL.h>
#include <stdbool.h>
#include <stdlib.h>

#include "window.h"

struct sb_window {
    SDL_Window *native_window;
    SDL_Renderer *renderer;
    Uint32 window_id;
    bool should_close;
    bool redraw_requested;
    sb_window_draw_callback draw_callback;
    void *userdata;
    sb_window_input_callback input_callback;
    void *input_userdata;
};

struct sb_canvas {
    SDL_Renderer *renderer;
};

/**
 * @brief Marks the window for redraw when an SDL event requires it.
 * @param window Window receiving the event.
 * @param event SDL event to process.
 * @returns None.
 */
static void sb_process_event(sb_window_t *window, const SDL_Event *event)
{
    if (event->type == SDL_QUIT) {
        window->should_close = true;
        return;
    }

    if (event->type == SDL_WINDOWEVENT &&
        event->window.windowID == window->window_id) {
        switch (event->window.event) {
            case SDL_WINDOWEVENT_CLOSE:
                window->should_close = true;
                break;
            case SDL_WINDOWEVENT_EXPOSED:
            case SDL_WINDOWEVENT_SIZE_CHANGED:
                window->redraw_requested = true;
                break;
            default:
                break;
        }
        return;
    }

    if (event->type != SDL_KEYDOWN ||
        event->key.windowID != window->window_id ||
        event->key.repeat ||
        !window->input_callback) {
        return;
    }

    sb_window_input_t input = {SB_KEY_UNKNOWN};
    switch (event->key.keysym.sym) {
        case SDLK_ESCAPE:
            input.key = SB_KEY_ESCAPE;
            break;
        case SDLK_1:
            input.key = SB_KEY_1;
            break;
        case SDLK_2:
            input.key = SB_KEY_2;
            break;
        default:
            break;
    }

    window->input_callback(&input, window->input_userdata);
}

/**
 * @brief Invokes the UI drawing callback and presents the frame.
 * @param window Window to render.
 * @returns None.
 */
static void sb_render_window(sb_window_t *window)
{
    sb_canvas_t canvas = {window->renderer};
    window->draw_callback(&canvas, window->userdata);
    SDL_RenderPresent(window->renderer);
    window->redraw_requested = false;
}

/**
 * @brief Creates an SDL window and renderer.
 * @param width Initial window width in pixels.
 * @param height Initial window height in pixels.
 * @param draw_callback Callback used to draw the window contents.
 * @param userdata Data passed to the draw callback.
 * @returns Pointer to the window, or NULL if creation fails.
 */
sb_window_t *sb_window_create(
    int width,
    int height,
    sb_window_draw_callback draw_callback,
    void *userdata
)
{
    if (width <= 0 || height <= 0 || !draw_callback) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Invalid window parameters.");
        return NULL;
    }

    SDL_SetMainReady();
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "SDL video initialization failed: %s", SDL_GetError());
        return NULL;
    }

    sb_window_t *window = (sb_window_t *)calloc(1, sizeof(*window));
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to allocate window state.");
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        return NULL;
    }

    window->native_window = SDL_CreateWindow(
        "SimpleBench",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
    );
    if (!window->native_window) {
        SDL_LogError(SDL_LOG_CATEGORY_VIDEO, "SDL window creation failed: %s", SDL_GetError());
        free(window);
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        return NULL;
    }

    window->renderer = SDL_CreateRenderer(
        window->native_window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (!window->renderer) {
        SDL_LogWarn(
            SDL_LOG_CATEGORY_RENDER,
            "Accelerated renderer unavailable, using software rendering: %s",
            SDL_GetError()
        );
        window->renderer = SDL_CreateRenderer(
            window->native_window,
            -1,
            SDL_RENDERER_SOFTWARE
        );
    }

    if (!window->renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "SDL renderer creation failed: %s", SDL_GetError());
        SDL_DestroyWindow(window->native_window);
        free(window);
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        return NULL;
    }

    window->window_id = SDL_GetWindowID(window->native_window);
    window->draw_callback = draw_callback;
    window->userdata = userdata;
    window->redraw_requested = true;
    return window;
}

/**
 * @brief Processes SDL events and renders requested frames.
 * @param window Window whose events are processed.
 * @returns True while the window remains open; otherwise false.
 */
bool sb_window_poll(sb_window_t *window)
{
    if (!window || window->should_close) {
        return false;
    }

    SDL_Event event;
    if (!window->redraw_requested && SDL_WaitEventTimeout(&event, 16)) {
        sb_process_event(window, &event);
    }

    while (SDL_PollEvent(&event)) {
        sb_process_event(window, &event);
    }

    if (window->should_close) {
        return false;
    }

    if (window->redraw_requested) {
        sb_render_window(window);
    }

    return true;
}

/**
 * @brief Sets the callback used to report translated keyboard input.
 * @param window Window receiving input.
 * @param input_callback Callback for key presses, or NULL to disable input.
 * @param userdata Data passed to the input callback.
 * @returns None.
 */
void sb_window_set_input_callback(
    sb_window_t *window,
    sb_window_input_callback input_callback,
    void *userdata
)
{
    if (!window) {
        return;
    }

    window->input_callback = input_callback;
    window->input_userdata = userdata;
}

/**
 * @brief Schedules the window contents for redraw.
 * @param window Window to redraw.
 * @returns None.
 */
void sb_window_request_redraw(sb_window_t *window)
{
    if (window) {
        window->redraw_requested = true;
    }
}

/**
 * @brief Destroys the SDL window and releases its resources.
 * @param window Window to destroy.
 * @returns None.
 */
void sb_window_destroy(sb_window_t *window)
{
    if (!window) {
        return;
    }

    SDL_DestroyRenderer(window->renderer);
    SDL_DestroyWindow(window->native_window);
    free(window);
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

/**
 * @brief Returns the canvas output width in pixels.
 * @param canvas Canvas to query.
 * @returns Width in pixels, or zero if it cannot be queried.
 */
int sb_canvas_get_width(const sb_canvas_t *canvas)
{
    int width = 0;
    int height = 0;
    if (!canvas || SDL_GetRendererOutputSize(canvas->renderer, &width, &height) != 0) {
        return 0;
    }
    return width;
}

/**
 * @brief Returns the canvas output height in pixels.
 * @param canvas Canvas to query.
 * @returns Height in pixels, or zero if it cannot be queried.
 */
int sb_canvas_get_height(const sb_canvas_t *canvas)
{
    int width = 0;
    int height = 0;
    if (!canvas || SDL_GetRendererOutputSize(canvas->renderer, &width, &height) != 0) {
        return 0;
    }
    return height;
}

/**
 * @brief Clears the canvas to a solid color.
 * @param canvas Canvas to clear.
 * @param color Clear color.
 * @returns None.
 */
void sb_canvas_clear(sb_canvas_t *canvas, sb_color_t color)
{
    if (!canvas) {
        return;
    }

    if (SDL_SetRenderDrawColor(
            canvas->renderer,
            color.red,
            color.green,
            color.blue,
            255
        ) != 0 ||
        SDL_RenderClear(canvas->renderer) != 0) {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "Failed to clear canvas: %s", SDL_GetError());
    }
}

/**
 * @brief Fills a rectangular region on the canvas with a solid color.
 * @param canvas Canvas to draw on.
 * @param x Left coordinate in pixels.
 * @param y Top coordinate in pixels.
 * @param width Rectangle width in pixels.
 * @param height Rectangle height in pixels.
 * @param color Fill color.
 * @returns None.
 */
void sb_canvas_fill_rect(
    sb_canvas_t *canvas,
    int x,
    int y,
    int width,
    int height,
    sb_color_t color
)
{
    if (!canvas || width <= 0 || height <= 0) {
        return;
    }

    SDL_Rect rect = {x, y, width, height};
    if (SDL_SetRenderDrawColor(
            canvas->renderer,
            color.red,
            color.green,
            color.blue,
            255
        ) != 0 ||
        SDL_RenderFillRect(canvas->renderer, &rect) != 0) {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "Failed to draw rectangle: %s", SDL_GetError());
    }
}
