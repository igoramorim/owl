#ifndef CAMERA_H
#define CAMERA_H

#include "vec.h"
#include <stdint.h>

// ################################################################################################
// Types
// ################################################################################################

typedef struct {
    uint32_t width;
    uint32_t height;
    float fov;
} camera_t;

camera_t create_camera(uint32_t width, uint32_t height);

// ################################################################################################
// Functions
// ################################################################################################

Vec3 viewport_to_canvas(camera_t cam, float x, float y, float z);
Vec3 project(camera_t cam, Vec3 v);

#endif
