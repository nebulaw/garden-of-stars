#version 410 core

#include "common.glsl"

in VS_OUT {
    vec3 worldPosition;
    vec3 worldNormal;
} fs_in;

layout (location = 0) out vec4 fragColor;

uniform vec3 uCameraPosition;
uniform vec3 uAlephCenter;

void main() {
    vec3 N = normalize(fs_in.worldNormal);
    vec3 toAleph = uAlephCenter - fs_in.worldPosition;
    float alephDistance = max(length(toAleph), 0.001);
    vec3 L = toAleph / alephDistance;
    vec3 V = normalize(uCameraPosition - fs_in.worldPosition);
    vec3 H = normalize(L + V);

    float diffuse = max(dot(N, L), 0.0);
    float specular = pow(max(dot(N, H), 0.0), 48.0);
    float falloff = 1.0 / (1.0 + 0.075 * alephDistance * alephDistance);

    float heightMask = saturate((fs_in.worldPosition.y + 1.0) / 8.0);
    vec3 baseStone = mix(vec3(0.055, 0.058, 0.064), vec3(0.115, 0.118, 0.126), heightMask);
    vec3 coolLift = vec3(0.012, 0.028, 0.046) * falloff * 0.42;
    vec3 ambient = baseStone * 0.21;
    vec3 direct = baseStone * diffuse * falloff * 1.2;
    vec3 sheen = vec3(0.36, 0.42, 0.5) * specular * falloff * 0.22;
    vec3 color = ambient + coolLift + direct + sheen;

    float cameraDistance = length(uCameraPosition - fs_in.worldPosition);
    float fogAmount = 1.0 - exp(-0.055 * cameraDistance * cameraDistance);
    vec3 fogColor = mix(vec3(0.025, 0.028, 0.034), vec3(0.04, 0.05, 0.066), falloff);
    color = mix(color, fogColor, fogAmount * 0.24);

    fragColor = vec4(color, 1.0);
}
