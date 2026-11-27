#ifndef WINDOW_H
#define WINDOW_H

#include <stdbool.h>

typedef struct sb_window sb_window_t;
typedef struct sb_canvas sb_canvas_t;

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} sb_color_t;

typedef enum {
    SB_KEY_UNKNOWN = 0,
    SB_KEY_ESCAPE,
    SB_KEY_1,
    SB_KEY_2
} sb_key_t;

typedef struct {
    sb_key_t key;
} sb_window_input_t;

typedef void (*sb_window_draw_callback)(sb_canvas_t *canvas, void *userdata);
typedef void (*sb_window_input_callback)(
    const sb_window_input_t *input,
    void *userdata
);

#ifdef __cplusplus
extern "C" {
#endif

sb_window_t *sb_window_create(
    int width,
    int height,
    sb_window_draw_callback draw_callback,
    void *userdata
);
bool sb_window_poll(sb_window_t *window);
void sb_window_set_input_callback(
    sb_window_t *window,
    sb_window_input_callback input_callback,
    void *userdata
);
void sb_window_request_redraw(sb_window_t *window);
void sb_window_destroy(sb_window_t *window);

int sb_canvas_get_width(const sb_canvas_t *canvas);
int sb_canvas_get_height(const sb_canvas_t *canvas);
void sb_canvas_clear(sb_canvas_t *canvas, sb_color_t color);
void sb_canvas_fill_rect(
    sb_canvas_t *canvas,
    int x,
    int y,
    int width,
    int height,
    sb_color_t color
);

#ifdef __cplusplus
}
#endif

#endif
