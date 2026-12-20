#include "camera.h"
#include "vec.h"

camera_t create_camera(uint32_t width, uint32_t height) {
    camera_t cam;
    cam.width = width;
    cam.height = height;

    return cam;
}

Vec3 viewport_to_canvas(camera_t cam, float x, float y, float z) {
    return (Vec3){
        // [0 width] and [0 height]
        // 0,0 is the middle of screen
        .x = (x + 1) / 2 * cam.width,
        .y = (y + 1) / 2 * cam.height,
        .z = z,
    };
}

Vec3 project(camera_t cam, Vec3 v) {
    float x = v.x / v.z;
    float y = v.y / v.z;
    float z = 1.0f / v.z;

    return viewport_to_canvas(cam, x, y, z);
}
