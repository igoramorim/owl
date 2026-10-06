#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif

#include <GLFW/glfw3.h>
#include <stdio.h>

#define W_WIDTH 800
#define W_HEIGHT 800

static uint32_t framebuffer[W_WIDTH * W_HEIGHT];

void put_pixel(uint32_t *framebuffer, uint32_t x, uint32_t y, uint32_t color) {
    uint32_t idx = W_WIDTH * y + x;
    framebuffer[idx] = color;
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
                put_pixel(framebuffer, x, y, 0xFF00FFFF);
            }
        }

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
