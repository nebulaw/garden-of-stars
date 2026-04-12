#version 410 core

#include "common.glsl"

layout (location = 0) in vec2 vUV;
layout (location = 0) out vec4 fragColor;

uniform vec2 uResolution;
uniform float uTime;
uniform vec2 uAlephScreenPos;
uniform float uAlephVisible;

void main() {
    vec2 centered = (gl_FragCoord.xy - uAlephScreenPos) / uResolution.y;
    float pulse = 0.5 + 0.5 * sin(uTime * 0.6);
    float radius2 = dot(centered, centered);

    vec3 aleph = vec3(0.2, 0.2, 1.8) * exp(-10.0 * radius2) * (0.85 + 0.15 * pulse);
    aleph += vec3(0.18, 0.24, 0.34) * exp(-36.0 * radius2);

    fragColor = vec4(max(aleph, 0.0) * uAlephVisible, 1.0);
}
