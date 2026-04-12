#version 410 core

layout (location = 0) in vec2 vUV;
layout (location = 0) out vec4 fragColor;

uniform sampler2D uHDRColor;

void main() {
    vec3 color = texture(uHDRColor, vUV).rgb;
    float luminance = dot(color, vec3(0.2126, 0.7152, 0.0722));
    float threshold = 1.35;
    float knee = 0.75;
    float response = smoothstep(threshold - knee, threshold + knee, luminance);
    fragColor = vec4(color * response, 1.0);
}
