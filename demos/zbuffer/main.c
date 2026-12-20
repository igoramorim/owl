#include <stdint.h>
#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "../src/camera.h"
#include "../src/gl.h"
#include "../src/vec.h"

#define W_WIDTH 400
#define W_HEIGHT 400
#define FPS 60

const double target_frame = 1.0 / FPS;
static uint32_t frame = 1;

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;

static framebuffer_t framebuffer;
static zbuffer_t zbuffer;
static camera_t camera;

static float angle;

#define CUBE_VERTICES 8
#define CUBE_FACES 36 / 3

Vec3 vertices[CUBE_VERTICES] = {
    {.x = 0.5, .y = 0.5, .z = 0.5f},
    {.x = -0.5, .y = 0.5, .z = 0.5f},
    {.x = -0.5, .y = -0.5, .z = 0.5f},
    {.x = 0.5, .y = -0.5, .z = 0.5f},

    {.x = 0.5, .y = 0.5, .z = -0.5f},
    {.x = -0.5, .y = 0.5, .z = -0.5f},
    {.x = -0.5, .y = -0.5, .z = -0.5f},
    {.x = 0.5, .y = -0.5, .z = -0.5f},
};

int faces[36] = {
    0,
    1,
    2,
    0,
    2,
    3,
    4,
    0,
    3,
    4,
    3,
    7,
    5,
    4,
    7,
    5,
    7,
    6,
    1,
    5,
    6,
    1,
    6,
    2,
    4,
    5,
    1,
    4,
    1,
    0,
    2,
    6,
    7,
    2,
    7,
    3,
};

uint32_t face_colors[CUBE_FACES] = {
    0xFF0000,
    0x00FF00,
    0x0000FF,

    0xFF0000,
    0x00FF00,
    0x0000FF,

    0xFFFF00,
    0x00FFFF,
    0xFF00FF,

    0xFFFF00,
    0x00FFFF,
    0xFF00FF,
};

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("ERROR: SDL_Init: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("demo: zbuffer", W_WIDTH, W_HEIGHT, 0, &window, &renderer)) {
        SDL_Log("ERROR: SDL_CreateWindowAndRenderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, W_WIDTH, W_HEIGHT);
    if (!texture) {
        SDL_Log("ERROR: SDL_CreateTexture: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    framebuffer = create_framebuffer(W_WIDTH, W_HEIGHT, 0x000000);
    zbuffer = create_zbuffer(W_WIDTH, W_HEIGHT);
    camera = create_camera(W_WIDTH, W_HEIGHT);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    uint64_t start = SDL_GetPerformanceCounter();

    // ############################################################################################
    // Start drawing to framebuffer
    // ############################################################################################

    clear_framebuffer(&framebuffer, 0x000000);
    clear_zbuffer(&zbuffer);

    angle += 45.0f * 1 / FPS;
    Vec3 translation = {0.0f, 0.0f, 2.0f};

    for (int f = 0; f < CUBE_FACES; f++) {
        Vec3 va = vertices[faces[f * 3 + 0]];
        Vec3 vb = vertices[faces[f * 3 + 1]];
        Vec3 vc = vertices[faces[f * 3 + 2]];

        Vec3 a = project(camera, translate(rotate_z(rotate_x(rotate_y(va, angle), angle), angle), translation));
        Vec3 b = project(camera, translate(rotate_z(rotate_x(rotate_y(vb, angle), angle), angle), translation));
        Vec3 c = project(camera, translate(rotate_z(rotate_x(rotate_y(vc, angle), angle), angle), translation));

        uint32_t color = face_colors[f];
        rasterize(&framebuffer, &zbuffer, a.x, a.y, a.z, b.x, b.y, b.z, c.x, c.y, c.z, color);
        // draw_triangle_fill(&framebuffer, a.x, a.y, b.x, b.y, c.x, c.y, color);
    }

    // ############################################################################################
    // End drawing to framebuffer
    // ############################################################################################

    // update texture with framebuffer data
    SDL_UpdateTexture(texture, NULL, framebuffer.data, framebuffer.width * sizeof(uint32_t));

    // render texture and display
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);

    // FPS control
    uint64_t end = SDL_GetPerformanceCounter();
    double elapsed = (double)(end - start) / (double)SDL_GetPerformanceFrequency();
    if (elapsed < target_frame) {
        SDL_Delay((uint32_t)((target_frame - elapsed) * 1000.0));
    }
    frame++;

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    destroy_framebuffer(&framebuffer);
    destroy_zbuffer(&zbuffer);
    SDL_DestroyTexture(texture);
}
