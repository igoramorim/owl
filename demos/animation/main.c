#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <math.h>

#include "../src/gl.h"

#define W_WIDTH 400
#define W_HEIGHT 400
#define FPS 60

const double target_frame = 1.0 / FPS;
static uint32_t frame = 1;

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;

static framebuffer_t framebuffer;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("ERROR: SDL_Init: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("demo: animation", W_WIDTH, W_HEIGHT, 0, &window, &renderer)) {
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

    draw_triangle_fill(&framebuffer, ax_rot, ay_rot, bx_rot, by_rot, cx_rot, cy_rot, 0xFF0000);
    put_pixel(&framebuffer, ax_rot, ay_rot, 0xFFFFFF);
    put_pixel(&framebuffer, bx_rot, by_rot, 0xFFFFFF);
    put_pixel(&framebuffer, cx_rot, cy_rot, 0xFFFFFF);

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
    SDL_DestroyTexture(texture);
}
