#version 410 core

#include "common.glsl"

layout (location = 0) in vec2 vUV;
layout (location = 0) out vec4 fragColor;

uniform vec2 uResolution;
uniform float uTime;

void main() {
    vec2 centered = (gl_FragCoord.xy - 0.5 * uResolution) / uResolution.y;
    float vignette = 1.0 - 0.35 * dot(centered, centered);
    float pulse = 0.5 + 0.5 * sin(uTime * 0.6);

    vec3 chamber = vec3(0.03, 0.035, 0.04);
    vec3 aleph = vec3(0.2, 0.2, 1.8) * exp(-6.0 * dot(centered, centered)) * (0.85 + 0.15 * pulse);
    vec3 color = chamber + aleph;

    fragColor = vec4(max(color * vignette, 0.0), 1.0);
}
