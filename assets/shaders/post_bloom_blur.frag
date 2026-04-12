#version 410 core

layout (location = 0) in vec2 vUV;
layout (location = 0) out vec4 fragColor;

uniform sampler2D uSource;
uniform vec2 uTexelSize;
uniform int uHorizontal;

void main() {
    vec2 axis = uHorizontal == 1 ? vec2(uTexelSize.x, 0.0) : vec2(0.0, uTexelSize.y);

    vec3 result = texture(uSource, vUV).rgb * 0.227027;
    result += texture(uSource, vUV + axis * 1.384615).rgb * 0.316216;
    result += texture(uSource, vUV - axis * 1.384615).rgb * 0.316216;
    result += texture(uSource, vUV + axis * 3.230769).rgb * 0.070270;
    result += texture(uSource, vUV - axis * 3.230769).rgb * 0.070270;

    fragColor = vec4(result, 1.0);
}
