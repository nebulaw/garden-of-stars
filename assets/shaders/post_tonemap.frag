#version 410 core

#include "common.glsl"

layout (location = 0) in vec2 vUV;
layout (location = 0) out vec4 fragColor;

uniform sampler2D uHDRColor;
uniform sampler2D uBloomColor;
uniform float uBloomStrength;

vec3 acesApprox(vec3 x) {
    const float a = 2.51;
    const float b = 0.03;
    const float c = 2.43;
    const float d = 0.59;
    const float e = 0.14;
    return saturate((x * (a * x + b)) / (x * (c * x + d) + e));
}

vec3 cinematicGrade(vec3 color) {
    float luminance = dot(color, vec3(0.2126, 0.7152, 0.0722));
    vec3 chroma = color - vec3(luminance);
    color = vec3(luminance) + chroma * 1.12;
    color.r *= 1.03;
    color.g *= 1.01;
    color.b *= 1.06;
    return max(color, 0.0);
}

void main() {
    vec3 hdr = texture(uHDRColor, vUV).rgb;
    vec3 bloom = texture(uBloomColor, vUV).rgb * uBloomStrength;
    hdr += bloom;
    hdr = cinematicGrade(hdr * 1.08);
    vec3 mapped = acesApprox(hdr);
    float luma = dot(mapped, vec3(0.2126, 0.7152, 0.0722));
    mapped = mix(vec3(luma), mapped, 1.08);
    float vignette = smoothstep(1.2, 0.18, length(vUV * 2.0 - 1.0));
    mapped *= mix(0.86, 1.0, vignette);
    mapped = pow(mapped, vec3(1.0 / 2.2));
    fragColor = vec4(mapped, 1.0);
}
