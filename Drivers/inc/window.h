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

typedef void (*sb_window_draw_callback)(sb_canvas_t *canvas, void *userdata);

sb_window_t *sb_window_create(
    int width,
    int height,
    sb_window_draw_callback draw_callback,
    void *userdata
);
bool sb_window_poll(sb_window_t *window);
void sb_window_request_redraw(sb_window_t *window);
void sb_window_destroy(sb_window_t *window);

void sb_canvas_clear(sb_canvas_t *canvas, sb_color_t color);
void sb_canvas_draw_text(
    sb_canvas_t *canvas,
    const char *text,
    int x,
    int y,
    int font_size,
    sb_color_t color
);

#endif
