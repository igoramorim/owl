#define _USE_MATH_DEFINES
#include <math.h>

#include "vec.h"

Vec3 rotate_x(Vec3 p, float angle) {
    float radians = angle * ((float)M_PI / 180.0f);
    float c = cosf(radians);
    float s = sinf(radians);

    return (Vec3){
        .x = p.x,
        .y = p.y * c - p.z * s,
        .z = p.y * s + p.z * c,
    };
}

Vec3 rotate_y(Vec3 p, float angle) {
    float radians = angle * ((float)M_PI / 180.0f);
    float c = cosf(radians);
    float s = sinf(radians);

    return (Vec3){
        .x = p.x * c - p.z * s,
        .y = p.y,
        .z = p.x * s + p.z * c,
    };
}

Vec3 rotate_z(Vec3 p, float angle) {
    float radians = angle * ((float)M_PI / 180.0f);
    float c = cosf(radians);
    float s = sinf(radians);

    return (Vec3){
        .x = p.x * c - p.y * s,
        .y = p.x * s + p.y * c,
        .z = p.z,
    };
}

Vec3 translate(Vec3 p, Vec3 t) {
    return (Vec3){
        .x = p.x + t.x,
        .y = p.y + t.y,
        .z = p.z + t.z,
    };
}
