#version 410 core

#include "camera.glsl"

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aNormal;

out VS_OUT {
    vec3 worldPosition;
    vec3 worldNormal;
} vs_out;

uniform mat3 uNormalMatrix;

void main() {
    vec4 worldPosition = uModel * vec4(aPosition, 1.0);
    vs_out.worldPosition = worldPosition.xyz;
    vs_out.worldNormal = transformNormal(uNormalMatrix, aNormal);
    gl_Position = uProjection * uView * worldPosition;
}
