#ifndef ALEPH_RECURSIVE_MAP_GLSL
#define ALEPH_RECURSIVE_MAP_GLSL

struct RecursiveSample {
    vec3 emission;
    float density;
};

uniform int uRecursionIterations;
uniform float uRecursionGain;

const int kMaxRecursionIterations = 8;
const float kRecursionEpsilon = 0.04;

mat2 alephRotation(float angle) {
    float c = cos(angle);
    float s = sin(angle);
    return mat2(c, -s, s, c);
}

float chamberEcho(vec3 q, float scale, float pulse) {
    vec3 chamber = abs(q) - vec3(0.24, 0.13, 0.46);
    float corridor = exp(-18.0 * abs(max(chamber.x, chamber.y))) * exp(-7.5 * abs(chamber.z));
    float roomShell = exp(-22.0 * abs(length(max(abs(q.xz) - vec2(0.28, 0.52), vec2(0.0))) - 0.02));
    float sightline = exp(-30.0 * abs(q.x)) * exp(-12.0 * abs(q.y)) * exp(-4.0 * abs(q.z - 0.22));
    return (0.55 * corridor + 0.25 * roomShell + 0.2 * sightline) * pulse / max(scale, 1e-4);
}

vec3 recursiveTransform(vec3 p, float time, float iterationFraction) {
    float r2 = max(dot(p, p), kRecursionEpsilon);
    vec3 q = p / r2;
    q.xz = alephRotation(0.36 + 0.12 * iterationFraction + time * 0.025) * q.xz;
    q.xy = alephRotation(-0.28 - 0.08 * iterationFraction) * q.xy;
    q.yz = alephRotation(0.19 + 0.05 * sin(time * 0.17 + iterationFraction * 4.0)) * q.yz;
    q *= mix(0.78, 0.62, iterationFraction);
    q += vec3(0.0, 0.045, 0.16 + 0.06 * iterationFraction);
    q += 0.05 * sin(vec3(q.z, q.x, q.y) * (2.4 + iterationFraction) + vec3(0.0, 1.3, 2.1));
    return q;
}

RecursiveSample sampleRecursiveContainment(vec3 local, float radius, float time) {
    vec3 q = local;
    float accumulatedDensity = 0.0;
    vec3 accumulatedEmission = vec3(0.0);
    float weight = 1.0;
    float scale = 1.0;
    int iterations = clamp(uRecursionIterations, 1, kMaxRecursionIterations);

    for (int i = 0; i < kMaxRecursionIterations; ++i) {
        if (i >= iterations) {
            break;
        }

        float iterationFraction = float(i) / float(max(iterations - 1, 1));
        q = recursiveTransform(q, time, iterationFraction);

        float chamberPulse = 0.5 + 0.5 * sin(8.0 * q.z + float(i) * 0.9 + time * 0.22);
        float echo = chamberEcho(q, scale, chamberPulse);
        float collapse = exp(-2.0 * dot(q, q));

        accumulatedDensity += weight * echo * (0.55 + 0.45 * collapse);
        accumulatedEmission += weight * echo * mix(
            vec3(0.28, 0.46, 1.18),
            vec3(1.05, 0.88, 0.60),
            chamberPulse
        );

        scale *= 1.85;
        weight *= clamp(uRecursionGain, 0.15, 0.9);
    }

    float radialGate = smoothstep(1.15, 0.04, radius);
    float centerGuard = smoothstep(0.02, 0.08, radius);

    RecursiveSample sampleValue;
    sampleValue.density = accumulatedDensity * radialGate * centerGuard * 0.46;
    sampleValue.emission = accumulatedEmission * radialGate * centerGuard * 0.28;
    return sampleValue;
}

#endif
