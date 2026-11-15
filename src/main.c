#define _USE_MATH_DEFINES
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <SDL3/SDL.h>

#define W_WIDTH 400
#define W_HEIGHT 400
#define FPS 60
#define FOV 45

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

int min(int a, int b) {
    return a < b ? a : b;
}

int max(int a, int b) {
    return a > b ? a : b;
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

typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

// cube front vertices
Vec3 vAf = {.x = -2, .y = -0.5, .z = 5};
Vec3 vBf = {.x = -2, .y = 0.5, .z = 5};
Vec3 vCf = {.x = -1, .y = 0.5, .z = 5};
Vec3 vDf = {.x = -1, .y = -0.5, .z = 5};

// cube back vertices
Vec3 vAb = {.x = -2, .y = -0.5, .z = 6};
Vec3 vBb = {.x = -2, .y = 0.5, .z = 6};
Vec3 vCb = {.x = -1, .y = 0.5, .z = 6};
Vec3 vDb = {.x = -1, .y = -0.5, .z = 6};

Vec2 viewport_to_canvas(float x, float y) {
    return (Vec2){
        // divide by two to put the origin in the center
        .x = x + (W_WIDTH / 2.0),
        .y = y + (W_HEIGHT / 2.0),
    };
}

float deg_to_rad(float deg) {
    return (deg * 0.5) * (M_PI / 180.0);
}

Vec2 project(Vec3 v) {
    float fov_rad = deg_to_rad(FOV);
    float viewport_distance = (W_WIDTH / 2.0) / tanf(fov_rad);

    float x = v.x * viewport_distance / v.z;
    float y = v.y * viewport_distance / v.z;

    return viewport_to_canvas(x, y);
}

void draw_cube() {
    // front face
    Vec2 vAfp = project(vAf);
    Vec2 vBfp = project(vBf);
    Vec2 vCfp = project(vCf);
    Vec2 vDfp = project(vDf);
    draw_line(framebuffer, vAfp.x, vAfp.y, vBfp.x, vBfp.y, 0x0000FF);
    draw_line(framebuffer, vBfp.x, vBfp.y, vCfp.x, vCfp.y, 0x0000FF);
    draw_line(framebuffer, vCfp.x, vCfp.y, vDfp.x, vDfp.y, 0x0000FF);
    draw_line(framebuffer, vDfp.x, vDfp.y, vAfp.x, vAfp.y, 0x0000FF);

    // back face
    Vec2 vAbp = project(vAb);
    Vec2 vBbp = project(vBb);
    Vec2 vCbp = project(vCb);
    Vec2 vDbp = project(vDb);
    draw_line(framebuffer, vAbp.x, vAbp.y, vBbp.x, vBbp.y, 0xFF0000);
    draw_line(framebuffer, vBbp.x, vBbp.y, vCbp.x, vCbp.y, 0xFF0000);
    draw_line(framebuffer, vCbp.x, vCbp.y, vDbp.x, vDbp.y, 0xFF0000);
    draw_line(framebuffer, vDbp.x, vDbp.y, vAbp.x, vAbp.y, 0xFF0000);

    // edges
    draw_line(framebuffer, vAfp.x, vAfp.y, vAbp.x, vAbp.y, 0x00FF00);
    draw_line(framebuffer, vBfp.x, vBfp.y, vBbp.x, vBbp.y, 0x00FF00);
    draw_line(framebuffer, vCfp.x, vCfp.y, vCbp.x, vCbp.y, 0x00FF00);
    draw_line(framebuffer, vDfp.x, vDfp.y, vDbp.x, vDbp.y, 0x00FF00);
}

void draw_rect(uint32_t *framebuffer, uint32_t center_x, uint32_t center_y, uint32_t hx, uint32_t hy, uint32_t color) {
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

void draw_rect_fill(uint32_t *framebuffer, uint32_t center_x, uint32_t center_y, uint32_t hx, uint32_t hy, uint32_t color) {
    int ax = center_x - hx;
    int ay = center_y - hy;

    int bx = center_x + hx;
    int by = center_y - hy;

    int cx = center_x - hx;
    int cy = center_y + hy;

    int dx = center_x + hx;
    int dy = center_y + hy;

    // bounding box
    int bbminx = min(min(ax, bx), cx);
    int bbminy = min(min(ay, by), cy);
    int bbmaxx = max(max(ax, bx), cx);
    int bbmaxy = max(max(ay, by), cy);

    for (int y = bbminy; y < bbmaxy; y++) {
        draw_line(framebuffer, bbminx, y, bbmaxx, y, color);
    }
}

void draw_triangle(uint32_t *framebuffer, uint32_t ax, uint32_t ay, uint32_t bx, uint32_t by, uint32_t cx, uint32_t cy, uint32_t color) {
    draw_line(framebuffer, ax, ay, bx, by, color);
    draw_line(framebuffer, bx, by, cx, cy, color);
    draw_line(framebuffer, ax, ay, cx, cy, color);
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

void draw_circle(uint32_t *framebuffer, uint32_t cx, uint32_t cy, uint32_t r, uint32_t color) {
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

void draw_circle_fill(uint32_t *framebuffer, uint32_t cx, uint32_t cy, uint32_t r, uint32_t color) {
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

        // int center_x = W_WIDTH / 2;
        // int center_y = W_HEIGHT / 2;
        // put_pixel(framebuffer, center_x, center_y, 0xFFFFFF);
        //
        // draw_rect_fill(framebuffer, center_x, center_y, 100, 100, 0x0000FF);
        // draw_circle_fill(framebuffer, center_x, center_y, 100, 0xFF0000);
        //
        // draw_circle(framebuffer, center_x, center_y, 80, 0x00FF00);
        // draw_rect(framebuffer, center_x, center_y, 80, 80, 0xFFFFFF);

        draw_cube();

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
