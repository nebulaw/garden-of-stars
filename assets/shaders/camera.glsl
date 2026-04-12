#ifndef ALEPH_CAMERA_GLSL
#define ALEPH_CAMERA_GLSL

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

vec3 transformNormal(mat3 normalMatrix, vec3 normal) {
    return normalize(normalMatrix * normal);
}

#endif
