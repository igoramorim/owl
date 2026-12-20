#ifndef GL_H
#define GL_H

#include <stdint.h>

// ################################################################################################
// Types
// ################################################################################################

typedef struct {
    uint32_t width;
    uint32_t height;
    uint32_t *data;
} framebuffer_t;

framebuffer_t create_framebuffer(uint32_t width, uint32_t height, uint32_t color);
void destroy_framebuffer(framebuffer_t *framebuffer);
void clear_framebuffer(framebuffer_t *framebuffer, uint32_t color);

typedef struct {
    uint32_t width;
    uint32_t height;
    float *data;
} zbuffer_t;

zbuffer_t create_zbuffer(uint32_t width, uint32_t height);
void destroy_zbuffer(zbuffer_t *zbuffer);
void clear_zbuffer(zbuffer_t *zbuffer);

// ################################################################################################
// Drawing Functions
// ################################################################################################

void put_pixel(framebuffer_t *framebuffer, uint32_t x, uint32_t y, uint32_t color);

void draw_line(framebuffer_t *framebuffer, int ax, int ay, int bx, int by, uint32_t color);

void draw_triangle(framebuffer_t *framebuffer, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t cx, uint32_t cy, uint32_t color);
void draw_triangle_fill(framebuffer_t *framebuffer, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t cx, uint32_t cy, uint32_t color);
void draw_triangle_fill_grad(framebuffer_t *framebuffer, uint32_t ax, uint32_t ay, uint32_t color_a, uint32_t bx, uint32_t by, uint32_t color_b, uint32_t cx, uint32_t cy, uint32_t color_c);

void draw_circle(framebuffer_t *framebuffer, uint32_t cx, uint32_t cy, uint32_t r, uint32_t color);
void draw_circle_fill(framebuffer_t *framebuffer, uint32_t cx, uint32_t cy, uint32_t r, uint32_t color);

void draw_rect(framebuffer_t *framebuffer, uint32_t center_x, uint32_t center_y, uint32_t hx, uint32_t hy, uint32_t color);
void draw_rect_fill(framebuffer_t *framebuffer, uint32_t center_x, uint32_t center_y, uint32_t hx, uint32_t hy, uint32_t color);

void rasterize(framebuffer_t *framebuffer, zbuffer_t *zbuffer, float ax, float ay, float az, float bx, float by, float bz, float cx, float cy, float cz, uint32_t color);

#endif
