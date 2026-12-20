#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#include "gl.h"

// ################################################################################################
// Types
// ################################################################################################

framebuffer_t create_framebuffer(uint32_t width, uint32_t height, uint32_t color) {
    framebuffer_t framebuffer;
    framebuffer.width = width;
    framebuffer.height = height;
    framebuffer.data = malloc(width * height * sizeof(uint32_t));

    for (uint32_t i = 0; i < width * height; i++) {
        framebuffer.data[i] = color;
    }

    return framebuffer;
}

void destroy_framebuffer(framebuffer_t *framebuffer) {
    if (framebuffer != NULL && framebuffer->data != NULL) {
        free(framebuffer->data);
    }
}

void clear_framebuffer(framebuffer_t *framebuffer, uint32_t color) {
    int size = framebuffer->width * framebuffer->height;
    for (int i = 0; i < size; i++) {
        framebuffer->data[i] = color;
    }
}

zbuffer_t create_zbuffer(uint32_t width, uint32_t height) {
    zbuffer_t zbuffer;
    zbuffer.width = width;
    zbuffer.height = height;
    zbuffer.data = malloc(width * height * sizeof(float));

    for (int i = 0; i < width * height; i++) {
        zbuffer.data[i] = -FLT_MAX;
    }

    return zbuffer;
}

void destroy_zbuffer(zbuffer_t *zbuffer) {
    if (zbuffer != NULL && zbuffer->data != NULL) {
        free(zbuffer->data);
    }
}

void clear_zbuffer(zbuffer_t *zbuffer) {
    int size = zbuffer->width * zbuffer->height;
    for (int i = 0; i < size; i++) {
        zbuffer->data[i] = -FLT_MAX;
    }
}

// ################################################################################################
// Utils Functions
// ################################################################################################

void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

int min(int a, int b) {
    return a < b ? a : b;
}

int max(int a, int b) {
    return a > b ? a : b;
}

// ################################################################################################
// Drawing Functions
// ################################################################################################

void put_pixel(framebuffer_t *framebuffer, uint32_t x, uint32_t y, uint32_t color) {
    if ((x >= framebuffer->width) || (y >= framebuffer->height)) return;
    if ((x < 0) || (y < 0)) return;

    uint32_t idx = framebuffer->width * y + x;
    framebuffer->data[idx] = color;
}

// https://en.wikipedia.org/wiki/Bresenham's_line_algorithm
void draw_line(framebuffer_t *framebuffer, int ax, int ay, int bx, int by, uint32_t color) {
    // steep means that line is more vertical than horizontal
    bool steep = abs(ax - bx) < abs(ay - by);
    if (steep) {
        // transpose the image: make it more horizontal than vertical
        swap(&ax, &ay);
        swap(&bx, &by);
    }

    if (ax > bx) {
        // make it left-to-right
        swap(&ax, &bx);
        swap(&ay, &by);
    }

    int y = ay;
    int ierr = 0;
    for (int x = ax; x <= bx; x++) {
        // if transposed, de-transpose
        if (steep) {
            put_pixel(framebuffer, y, x, color);
        } else {
            put_pixel(framebuffer, x, y, color);
        }

        ierr += 2 * abs(by - ay);
        if (ierr > bx - ax) {
            y += by > ay ? 1 : -1;
            ierr -= 2 * (bx - ax);
        }
    }
}

void draw_triangle(framebuffer_t *framebuffer, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t cx, uint32_t cy, uint32_t color) {
    draw_line(framebuffer, ax, ay, bx, by, color);
    draw_line(framebuffer, bx, by, cx, cy, color);
    draw_line(framebuffer, ax, ay, cx, cy, color);
}

float signed_triangle_area(int ax, int ay, int bx, int by, int cx, int cy) {
    // https://en.wikipedia.org/wiki/Shoelace_formula
    return .5 * ((by - ay) * (bx + ax) + (cy - by) * (cx + bx) + (ay - cy) * (ax + cx));
}

void draw_triangle_fill(framebuffer_t *framebuffer, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t cx, uint32_t cy, uint32_t color) {
    // bounding box
    int bbminx = min(min(ax, bx), cx);
    int bbminy = min(min(ay, by), cy);
    int bbmaxx = max(max(ax, bx), cx);
    int bbmaxy = max(max(ay, by), cy);

    float total_area = signed_triangle_area(ax, ay, bx, by, cx, cy);

    for (int x = bbminx; x <= bbmaxx; x++) {
        for (int y = bbminy; y <= bbmaxy; y++) {
            // https://en.wikipedia.org/wiki/Barycentric_coordinate_system
            float alpha = signed_triangle_area(x, y, bx, by, cx, cy) / total_area;
            float beta = signed_triangle_area(x, y, cx, cy, ax, ay) / total_area;
            float gamma = signed_triangle_area(x, y, ax, ay, bx, by) / total_area;
            if (alpha < 0 || beta < 0 || gamma < 0) continue; // do not draw pixel outside the triangle

            put_pixel(framebuffer, x, y, color);
        }
    }
}

void draw_triangle_fill_grad(framebuffer_t *framebuffer, uint32_t ax, uint32_t ay, uint32_t color_a, uint32_t bx, uint32_t by, uint32_t color_b, uint32_t cx, uint32_t cy, uint32_t color_c) {
    // bounding box
    int bbminx = min(min(ax, bx), cx);
    int bbminy = min(min(ay, by), cy);
    int bbmaxx = max(max(ax, bx), cx);
    int bbmaxy = max(max(ay, by), cy);

    float total_area = signed_triangle_area(ax, ay, bx, by, cx, cy);

    for (int x = bbminx; x <= bbmaxx; x++) {
        for (int y = bbminy; y <= bbmaxy; y++) {
            // https://en.wikipedia.org/wiki/Barycentric_coordinate_system
            float alpha = signed_triangle_area(x, y, bx, by, cx, cy) / total_area;
            float beta = signed_triangle_area(x, y, cx, cy, ax, ay) / total_area;
            float gamma = signed_triangle_area(x, y, ax, ay, bx, by) / total_area;
            if (alpha < 0 || beta < 0 || gamma < 0) continue; // do not draw pixel outside the triangle

            uint32_t car = (color_a >> 16) & 0xFF;
            uint32_t cag = (color_a >> 8) & 0xFF;
            uint32_t cab = color_a & 0xFF;

            uint32_t cbr = (color_b >> 16) & 0xFF;
            uint32_t cbg = (color_b >> 8) & 0xFF;
            uint32_t cbb = color_b & 0xFF;

            uint32_t ccr = (color_c >> 16) & 0xFF;
            uint32_t ccg = (color_c >> 8) & 0xFF;
            uint32_t ccb = color_c & 0xFF;

            uint32_t r = (alpha * car) + (beta * cbr) + (gamma * ccr);
            uint32_t g = (alpha * cag) + (beta * cbg) + (gamma * ccg);
            uint32_t b = (alpha * cab) + (beta + cbb) + (gamma * ccb);

            uint32_t color = (r << 16) | (g << 8) | b;
            put_pixel(framebuffer, x, y, color);
        }
    }
}

void draw_circle(framebuffer_t *framebuffer, uint32_t cx, uint32_t cy, uint32_t r, uint32_t color) {
    // https://en.wikipedia.org/wiki/Midpoint_circle_algorithm
    int x = 0;
    int y = r;
    int p = 1 - r;

    while (x < y) {
        if (p < 0) { // inside the circle
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * x - 2 * y + 1;
        }

        put_pixel(framebuffer, cx + x, cy + y, color);
        put_pixel(framebuffer, cx + x, cy - y, color);
        put_pixel(framebuffer, cx - x, cy + y, color);
        put_pixel(framebuffer, cx - x, cy - y, color);
        put_pixel(framebuffer, cx + y, cy + x, color);
        put_pixel(framebuffer, cx + y, cy - x, color);
        put_pixel(framebuffer, cx - y, cy + x, color);
        put_pixel(framebuffer, cx - y, cy - x, color);

        x++;
    }
}

void draw_circle_fill(framebuffer_t *framebuffer, uint32_t cx, uint32_t cy, uint32_t r, uint32_t color) {
    // https://en.wikipedia.org/wiki/Midpoint_circle_algorithm
    int x = 0;
    int y = r;
    int p = 1 - r;

    while (x < y) {
        if (p < 0) { // inside the circle
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * x - 2 * y + 1;
        }

        draw_line(framebuffer, cx + x, cy + y, cx - x, cy + y, color); // bottom
        draw_line(framebuffer, cx + x, cy - y, cx - x, cy - y, color); // top
        draw_line(framebuffer, cx + y, cy + x, cx - y, cy + x, color); // bottom inside
        draw_line(framebuffer, cx + y, cy - x, cx - y, cy - x, color); // top inside

        x++;
    }
}

void draw_rect(framebuffer_t *framebuffer, uint32_t center_x, uint32_t center_y, uint32_t hx, uint32_t hy, uint32_t color) {
    int ax = center_x - hx;
    int ay = center_y - hy;

    int bx = center_x + hx;
    int by = center_y - hy;

    int cx = center_x - hx;
    int cy = center_y + hy;

    int dx = center_x + hx;
    int dy = center_y + hy;

    draw_line(framebuffer, ax, ay, bx, by, color);
    draw_line(framebuffer, ax, ay, cx, cy, color);
    draw_line(framebuffer, bx, by, dx, dy, color);
    draw_line(framebuffer, cx, cy, dx, dy, color);
}

void draw_rect_fill(framebuffer_t *framebuffer, uint32_t center_x, uint32_t center_y, uint32_t hx, uint32_t hy, uint32_t color) {
    int ax = center_x - hx;
    int ay = center_y - hy;

    int bx = center_x + hx;
    int by = center_y - hy;

    int cx = center_x - hx;
    int cy = center_y + hy;

    // bounding box
    int bbminx = min(min(ax, bx), cx);
    int bbminy = min(min(ay, by), cy);
    int bbmaxx = max(max(ax, bx), cx);
    int bbmaxy = max(max(ay, by), cy);

    for (int y = bbminy; y < bbmaxy; y++) {
        draw_line(framebuffer, bbminx, y, bbmaxx, y, color);
    }
}

void rasterize(framebuffer_t *framebuffer, zbuffer_t *zbuffer, float ax, float ay, float az, float bx, float by, float bz, float cx, float cy, float cz, uint32_t color) {
    // bounding box
    int bbminx = max(0, min(min(ax, bx), cx));
    int bbminy = max(0, min(min(ay, by), cy));
    int bbmaxx = min(framebuffer->width - 1, max(max(ax, bx), cx));
    int bbmaxy = min(framebuffer->height - 1, max(max(ay, by), cy));

    float total_area = signed_triangle_area(ax, ay, bx, by, cx, cy);
    // backface culling: triangles with negative area are behind
    // and do not draw triangles that cover less than a pixel
    if (fabsf(total_area) < 1.0f) return;

    for (int x = bbminx; x <= bbmaxx; x++) {
        for (int y = bbminy; y <= bbmaxy; y++) {
            // https://en.wikipedia.org/wiki/Barycentric_coordinate_system
            float alpha = signed_triangle_area(x, y, bx, by, cx, cy) / total_area;
            float beta = signed_triangle_area(x, y, cx, cy, ax, ay) / total_area;
            float gamma = signed_triangle_area(x, y, ax, ay, bx, by) / total_area;
            if (alpha < 0 || beta < 0 || gamma < 0) continue; // do not draw pixel outside the triangle

            float z = (alpha * az) + (beta * bz) + (gamma * cz);
            // discard pixels that the depth (z) is less than the one we already have
            if (z < zbuffer->data[zbuffer->width * y + x]) continue;

            zbuffer->data[zbuffer->width * y + x] = z;
            put_pixel(framebuffer, x, y, color);
        }
    }
}
