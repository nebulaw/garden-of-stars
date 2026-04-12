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
    vec3 baseStone = mix(vec3(0.08, 0.085, 0.09), vec3(0.16, 0.165, 0.17), heightMask);
    vec3 coolLift = vec3(0.03, 0.05, 0.07) * falloff * 0.6;
    vec3 ambient = baseStone * 0.26;
    vec3 direct = baseStone * diffuse * falloff * 1.7;
    vec3 sheen = vec3(0.42, 0.48, 0.55) * specular * falloff * 0.35;

    fragColor = vec4(ambient + coolLift + direct + sheen, 1.0);
}
