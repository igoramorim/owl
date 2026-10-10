#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif

#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define W_WIDTH 128
#define W_HEIGHT 128

static uint32_t framebuffer[W_WIDTH * W_HEIGHT];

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
    if (!glfwInit()) {
        fprintf(stderr, "ERROR: init GLFW\n");
        return -1;
    }

    GLFWwindow *window = glfwCreateWindow(W_WIDTH, W_HEIGHT, "crender", NULL, NULL);
    if (!window) {
        fprintf(stderr, "ERROR: create GLFW window\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    GLuint tex_id;
    glGenTextures(1, &tex_id);
    glBindTexture(GL_TEXTURE_2D, tex_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glBindTexture(GL_TEXTURE_2D, 0);
    glEnable(GL_TEXTURE_2D);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        for (int y = 0; y < W_HEIGHT; y++) {
            for (int x = 0; x < W_WIDTH; x++) {
                put_pixel(framebuffer, x, y, 0x000000FF);
            }
        }

        // int ax = 7, ay = 3;
        // int bx = 12, by = 37;
        // int cx = 62, cy = 53;

        // draw_line(framebuffer, ax, ay, bx, by, 0xFF000FFF);
        // draw_line(framebuffer, cx, cy, bx, by, 0x00FF00FF);
        // draw_line(framebuffer, ax, ay, cx, cy, 0x0000FFFF);

        // draw_triangle(framebuffer, ax, ay, bx, by, cx, cy, 0xFF0000FF);

        draw_triangle_fill(framebuffer, 7, 45, 35, 100, 45, 60, 0xFF0000FF);
        draw_triangle_fill(framebuffer, 120, 35, 90, 5, 45, 110, 0xFFFFFFFF);
        draw_triangle_fill(framebuffer, 115, 83, 80, 90, 85, 120, 0x00FF00FF);

        // put_pixel(framebuffer, ax, ay, 0xFFFFFFFF);
        // put_pixel(framebuffer, bx, by, 0xFFFFFFFF);
        // put_pixel(framebuffer, cx, cy, 0xFFFFFFFF);

        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(0, 0, 0, 255);

        glBindTexture(GL_TEXTURE_2D, tex_id);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, W_WIDTH, W_HEIGHT, 0, GL_RGBA, GL_UNSIGNED_INT_8_8_8_8, framebuffer);

        glBegin(GL_QUADS);
        glTexCoord2f(0.0, 1.0);
        glVertex2f(-1.0, -1.0);
        glTexCoord2f(1.0, 1.0);
        glVertex2f(1.0, -1.0);
        glTexCoord2f(1.0, 0.0);
        glVertex2f(1.0, 1.0);
        glTexCoord2f(0.0, 0.0);
        glVertex2f(-1.0, 1.0);
        glEnd();

        glfwSwapBuffers(window);
    }

    glDeleteTextures(1, &tex_id);
    glfwTerminate();
    return 0;
}
