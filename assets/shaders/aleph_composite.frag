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
uniform int uDebugMode;
uniform mat4 uInvViewProjection;
uniform sampler2D uSceneDepth;

const int kStepCount = 48;
const float kExtinctionScale = 1.45;
const float kMinTransmittance = 0.02;

vec3 falseColor(float t) {
    t = saturate(t);
    vec3 a = vec3(0.02, 0.04, 0.10);
    vec3 b = vec3(0.05, 0.45, 1.15);
    vec3 c = vec3(0.20, 1.10, 0.78);
    vec3 d = vec3(1.35, 0.78, 0.16);
    if (t < 0.33) {
        return mix(a, b, t / 0.33);
    }
    if (t < 0.66) {
        return mix(b, c, (t - 0.33) / 0.33);
    }
    return mix(c, d, (t - 0.66) / 0.34);
}

vec3 motifIdColor(int motifId) {
    if (motifId == 0) {
        return vec3(0.12, 0.78, 1.0);
    }
    if (motifId == 1) {
        return vec3(0.05, 0.95, 0.78);
    }
    if (motifId == 2) {
        return vec3(1.0, 0.15, 0.42);
    }
    if (motifId == 3) {
        return vec3(0.92, 0.84, 0.22);
    }
    return vec3(0.74, 0.34, 1.0);
}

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
    vec3 accumRecursive = vec3(0.0);
    vec3 accumEmission = vec3(0.0);
    vec3 accumRecursiveEmission = vec3(0.0);
    vec4 accumWeightsA = vec4(0.0);
    float accumWeightCorridor = 0.0;
    float transmittance = 1.0;
    float densityIntegral = 0.0;
    float coreDensityIntegral = 0.0;
    float extinctionWeighted = 0.0;
    float extinctionGradient = 0.0;
    float extinctionWeightSum = 0.0;
    float previousSigmaT = -1.0;

    for (int i = 0; i < kStepCount; ++i) {
        if (t >= tExit || transmittance < kMinTransmittance) {
            break;
        }

        vec3 samplePosition = ro + rd * (t + 0.5 * ds);
        VolumeSample sampleValue = sampleAlephField(samplePosition, rd, uAlephCenter, uTime);
        float sigmaT = sampleValue.density * kExtinctionScale;
        float alpha = 1.0 - exp(-sigmaT * ds);
        float sampleWeight = transmittance * alpha;

        accum += sampleWeight * sampleValue.emission;
        accumRecursive += sampleWeight * vec3(sampleValue.recursiveDensity);
        accumEmission += sampleWeight * sampleValue.emission;
        accumRecursiveEmission += sampleWeight * sampleValue.recursiveEmission;
        accumWeightsA += sampleWeight * sampleValue.motifWeights;
        accumWeightCorridor += sampleWeight * sampleValue.corridorWeight;
        densityIntegral += sampleValue.density * ds;
        coreDensityIntegral += sampleValue.coreDensity * ds;
        extinctionWeighted += sampleWeight * sigmaT;
        extinctionWeightSum += sampleWeight;
        if (previousSigmaT >= 0.0) {
            extinctionGradient += sampleWeight * abs(sigmaT - previousSigmaT);
        }
        previousSigmaT = sigmaT;
        transmittance *= (1.0 - alpha);
        t += ds;
    }

    float opacity = 1.0 - transmittance;
    if (opacity <= 1e-4) {
        discard;
    }

    vec3 debugColor = accum;
    if (uDebugMode == 1) {
        float densityView = 1.0 - exp(-coreDensityIntegral * 2.4);
        debugColor = falseColor(densityView);
    } else if (uDebugMode == 2) {
        float averageSigma = extinctionWeighted / max(extinctionWeightSum, 1e-4);
        float gradientView = 1.0 - exp(-extinctionGradient * 18.0);
        float fieldView = 1.0 - exp(-averageSigma * 0.55);
        debugColor = mix(vec3(0.03, 0.05, 0.09), vec3(0.16, 0.48, 0.92), fieldView);
        debugColor += vec3(1.0, 0.92, 0.55) * gradientView;
        debugColor *= 0.85 + 0.15 * (1.0 - transmittance);
    } else if (uDebugMode == 3) {
        float totalWeight = dot(accumWeightsA, vec4(1.0)) + accumWeightCorridor;
        vec4 normalizedWeightsA = accumWeightsA / max(totalWeight, 1e-4);
        float normalizedCorridor = accumWeightCorridor / max(totalWeight, 1e-4);
        int dominantId = 0;
        float dominantWeight = normalizedWeightsA.x;
        if (normalizedWeightsA.y > dominantWeight) {
            dominantId = 1;
            dominantWeight = normalizedWeightsA.y;
        }
        if (normalizedWeightsA.z > dominantWeight) {
            dominantId = 2;
            dominantWeight = normalizedWeightsA.z;
        }
        if (normalizedWeightsA.w > dominantWeight) {
            dominantId = 3;
            dominantWeight = normalizedWeightsA.w;
        }
        if (normalizedCorridor > dominantWeight) {
            dominantId = 4;
            dominantWeight = normalizedCorridor;
        }
        float confidence = saturate((dominantWeight - 0.2) / 0.45);
        debugColor = mix(vec3(0.08, 0.08, 0.1), motifIdColor(dominantId), confidence);
        debugColor *= 0.5 + 0.5 * (1.0 - transmittance);
    } else if (uDebugMode == 4) {
        float recursiveView = 1.0 - exp(-dot(accumRecursive, vec3(0.3333)) * 10.0);
        debugColor = mix(vec3(0.02, 0.015, 0.04), vec3(0.95, 0.78, 1.0), recursiveView);
    } else if (uDebugMode == 5) {
        vec3 recursiveView = accumRecursiveEmission / max(opacity, 1e-4);
        debugColor = pow(recursiveView / (vec3(1.0) + recursiveView), vec3(0.85));
    }

    fragColor = vec4(debugColor, opacity);
}
