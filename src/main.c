#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <SDL3/SDL.h>

#define W_WIDTH 400
#define W_HEIGHT 400
#define FPS 60

static uint32_t framebuffer[W_WIDTH * W_HEIGHT];

void clear_framebuffer(uint32_t *framebuffer, uint32_t color) {
    for (uint32_t i = 0; i < W_WIDTH * W_HEIGHT; i++) {
        framebuffer[i] = color;
    }
}
void put_pixel(uint32_t *framebuffer, uint32_t x, uint32_t y, uint32_t color) {
    if ((x >= W_WIDTH) || (y >= W_HEIGHT)) return;
    if ((x < 0) || (y < 0)) return;

    uint32_t idx = W_WIDTH * y + x;
    framebuffer[idx] = color;
}

void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// https://en.wikipedia.org/wiki/Bresenham's_line_algorithm
void draw_line(uint32_t *framebuffer, int ax, int ay, int bx, int by, uint32_t color) {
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

void draw_triangle(uint32_t *framebuffer, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t cx, uint32_t cy, uint32_t color) {
    draw_line(framebuffer, ax, ay, bx, by, color);
    draw_line(framebuffer, bx, by, cx, cy, color);
    draw_line(framebuffer, ax, ay, cx, cy, color);
}

int min(int a, int b) {
    return a < b ? a : b;
}

int max(int a, int b) {
    return a > b ? a : b;
}

float signed_triangle_area(int ax, int ay, int bx, int by, int cx, int cy) {
    // https://en.wikipedia.org/wiki/Shoelace_formula
    return .5 * ((by - ay) * (bx + ax) + (cy - by) * (cx + bx) + (ay - cy) * (ax + cx));
}

void draw_triangle_fill(uint32_t *framebuffer, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t cx, uint32_t cy, uint32_t color) {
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

int main(void) {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_Event event;

    const double target_frame = 1.0 / FPS;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "ERROR: SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow("crender", W_WIDTH, W_HEIGHT, 0);
    if (window == NULL) {
        fprintf(stderr, "ERROR: SDL_CreateWindow: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    renderer = SDL_CreateRenderer(window, NULL);
    if (renderer == NULL) {
        fprintf(stderr, "ERROR: SDL_CreateRenderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, W_WIDTH, W_HEIGHT);
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
    if (texture == NULL) {
        fprintf(stderr, "ERROR: SDL_CreateTexture: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool is_running = true;
    uint32_t frame = 1;
    while (is_running) {
        uint64_t start = SDL_GetPerformanceCounter();

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                is_running = false;
            }
        }

        clear_framebuffer(framebuffer, 0x000000);

        // int ax = 7, ay = 3;
        // int bx = 12, by = 37;
        // int cx = 62, cy = 53;

        // draw_line(framebuffer, ax, ay, bx, by, 0xFF000F);
        // draw_line(framebuffer, cx, cy, bx, by, 0x00FF00);
        // draw_line(framebuffer, ax, ay, cx, cy, 0x0000FF);

        // draw_triangle(framebuffer, ax, ay, bx, by, cx, cy, 0xFF0000);

        // draw_triangle_fill(framebuffer, 7, 45, 35, 100, 45, 60, 0xFF0000);
        // draw_triangle_fill(framebuffer, 120, 35, 90, 5, 45, 110, 0x00FF00);
        // draw_triangle_fill(framebuffer, 115, 83, 80, 90, 85, 120, 0x0000FF);

        double a = (45 * 3.1415 / 180.0) + (frame * 0.03);
        double c = cos(a);
        double s = sin(a);

        int center_x = W_WIDTH / 2;
        int center_y = W_HEIGHT / 2;
        int length = 50;

        int ax = center_x;
        int ay = center_y - length;
        int ax_rot = center_x + (ax - center_x) * c - (ay - center_y) * s;
        int ay_rot = center_y + (ax - center_x) * s + (ay - center_y) * c;

        int bx = center_x - length;
        int by = center_y + length;
        int bx_rot = center_x + (bx - center_x) * c - (by - center_y) * s;
        int by_rot = center_y + (bx - center_x) * s + (by - center_y) * c;

        int cx = center_x + length;
        int cy = center_y + length;
        int cx_rot = center_x + (cx - center_x) * c - (cy - center_y) * s;
        int cy_rot = center_y + (cx - center_x) * s + (cy - center_y) * c;

        draw_triangle_fill(framebuffer, ax_rot, ay_rot, bx_rot, by_rot, cx_rot, cy_rot, 0xFF0000);
        put_pixel(framebuffer, ax_rot, ay_rot, 0xFFFFFF);
        put_pixel(framebuffer, bx_rot, by_rot, 0xFFFFFF);
        put_pixel(framebuffer, cx_rot, cy_rot, 0xFFFFFF);

        // update texture with framebuffer data
        SDL_UpdateTexture(texture, NULL, framebuffer, W_WIDTH * sizeof(uint32_t));

        // render texture and display
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, NULL, NULL);
        SDL_RenderPresent(renderer);

        uint64_t end = SDL_GetPerformanceCounter();
        double elapsed = (double)(end - start) / (double)SDL_GetPerformanceFrequency();
        if (elapsed < target_frame) {
            SDL_Delay((uint32_t)((target_frame - elapsed) * 1000.0));
        }

        frame++;
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
