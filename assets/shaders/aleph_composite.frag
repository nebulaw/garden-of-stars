#version 410 core

#include "common.glsl"
#include "volume_aleph.glsl"

layout (location = 0) in vec2 vUV;
layout (location = 0) out vec4 fragColor;

uniform vec2 uResolution;
uniform float uTime;
uniform vec3 uCameraPosition;
uniform vec3 uAlephCenter;
uniform float uAlephRadius;
uniform mat4 uInvViewProjection;
uniform sampler2D uSceneDepth;

const int kStepCount = 48;
const float kExtinctionScale = 1.45;
const float kMinTransmittance = 0.02;

bool intersectSphere(vec3 ro, vec3 rd, vec3 center, float radius, out float tEnter, out float tExit) {
    vec3 oc = ro - center;
    float a = dot(rd, rd);
    float b = 2.0 * dot(oc, rd);
    float c = dot(oc, oc) - radius * radius;
    float disc = b * b - 4.0 * a * c;
    if (disc < 0.0) {
        return false;
    }

    float sqrtDisc = sqrt(disc);
    float invDenom = 0.5 / a;
    float t0 = (-b - sqrtDisc) * invDenom;
    float t1 = (-b + sqrtDisc) * invDenom;
    tEnter = min(t0, t1);
    tExit = max(t0, t1);
    return tExit > 0.0;
}

vec3 reconstructWorldPosition(vec2 uv, float depth) {
    vec4 clip = vec4(uv * 2.0 - 1.0, depth * 2.0 - 1.0, 1.0);
    vec4 world = uInvViewProjection * clip;
    return world.xyz / max(world.w, 1e-6);
}

vec3 worldRayDirection(vec2 fragCoord) {
    vec2 uv = fragCoord / uResolution;
    vec2 ndc = uv * 2.0 - 1.0;
    vec4 nearPoint = uInvViewProjection * vec4(ndc, -1.0, 1.0);
    vec4 farPoint = uInvViewProjection * vec4(ndc, 1.0, 1.0);
    nearPoint /= max(nearPoint.w, 1e-6);
    farPoint /= max(farPoint.w, 1e-6);
    return normalize(farPoint.xyz - nearPoint.xyz);
}

void main() {
    vec3 ro = uCameraPosition;
    vec3 rd = worldRayDirection(gl_FragCoord.xy);

    float tEnter = 0.0;
    float tExit = 0.0;
    if (!intersectSphere(ro, rd, uAlephCenter, uAlephRadius, tEnter, tExit)) {
        discard;
    }

    tEnter = max(tEnter, 0.0);

    float sceneDepth = texture(uSceneDepth, vUV).r;
    if (sceneDepth < 1.0) {
        vec3 sceneWorld = reconstructWorldPosition(vUV, sceneDepth);
        float tScene = dot(sceneWorld - ro, rd);
        tExit = min(tExit, tScene);
    }

    if (tExit <= tEnter) {
        discard;
    }

    float segmentLength = tExit - tEnter;
    float ds = segmentLength / float(kStepCount);
    float jitter = fract(sin(dot(gl_FragCoord.xy, vec2(12.9898, 78.233))) * 43758.5453);
    float t = tEnter + ds * jitter;

    vec3 accum = vec3(0.0);
    float transmittance = 1.0;

    for (int i = 0; i < kStepCount; ++i) {
        if (t >= tExit || transmittance < kMinTransmittance) {
            break;
        }

        vec3 samplePosition = ro + rd * (t + 0.5 * ds);
        VolumeSample sampleValue = sampleAlephField(samplePosition, rd, uAlephCenter, uTime);
        float sigmaT = sampleValue.density * kExtinctionScale;
        float alpha = 1.0 - exp(-sigmaT * ds);

        accum += transmittance * alpha * sampleValue.emission;
        transmittance *= (1.0 - alpha);
        t += ds;
    }

    float opacity = 1.0 - transmittance;
    if (opacity <= 1e-4) {
        discard;
    }

    fragColor = vec4(accum, opacity);
}
