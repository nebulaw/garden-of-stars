#ifndef ALEPH_COMMON_GLSL
#define ALEPH_COMMON_GLSL

const float ALEPH_PI = 3.14159265358979323846;

vec3 saturate(vec3 v) {
    return clamp(v, vec3(0.0), vec3(1.0));
}

float saturate(float v) {
    return clamp(v, 0.0, 1.0);
}

#endif
