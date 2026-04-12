#ifndef ALEPH_VOLUME_ALEPH_GLSL
#define ALEPH_VOLUME_ALEPH_GLSL

#include "recursive_map.glsl"
#include "worlds.glsl"

struct VolumeSample {
    vec3 emission;
    float density;
};

float hash13(vec3 p) {
    p = fract(p * 0.1031);
    p += dot(p, p.yzx + 33.33);
    return fract((p.x + p.y) * p.z);
}

float softShells(float radius, float frequency, float sharpness) {
    float shells = 0.5 + 0.22 * cos(radius * frequency);
    return pow(shells, sharpness);
}

VolumeSample sampleAlephField(vec3 position, vec3 direction, vec3 center, float time) {
    vec3 local = position - center;
    float radius = length(local);
    vec3 localDir = radius > 1e-4 ? local / radius : vec3(0.0, 1.0, 0.0);
    vec4 weights = angularWeights(direction);

    float radialCompression = exp(-2.35 * pow(radius, 1.35));
    float radialCore = exp(-2.8 * radius * radius);
    float shellInterference = softShells(radius, 18.0, 3.2) * exp(-1.2 * radius);
    float directional = 0.58 + 0.42 * pow(max(dot(localDir, normalize(vec3(0.45, 0.82, -0.32))), 0.0), 2.0);
    float harmonic = 0.5 + 0.5 * sin(5.0 * local.x - 3.5 * local.z + 1.7 * local.y + time * 0.35);
    float warped = 0.5 + 0.5 * sin(6.5 * local.x + 4.2 * local.y - 5.4 * local.z + 0.8 * sin(local.z * 3.0) + time * 0.28);
    float spark = smoothstep(0.982, 0.998, hash13(floor(local * 7.5)));
    float fragmentGate = smoothstep(1.18, 0.12, radius);

    WorldFragmentSample stellar = stellarWorld(local, radius);
    WorldFragmentSample oceanic = oceanicWorld(local, radius, time);
    WorldFragmentSample lattice = latticeWorld(local, radius);
    WorldFragmentSample corridor = corridorWorld(local, radius);
    RecursiveSample recursive = sampleRecursiveContainment(local, radius, time);

    float density = radialCompression * (0.5 + 0.5 * warped);
    density += radialCore * (0.32 + 0.28 * harmonic);
    density += 0.24 * shellInterference;
    density *= directional;
    density += spark * 0.12 * exp(-4.0 * radius);
    density += fragmentGate * (
        stellar.density * weights.x * 0.32 +
        oceanic.density * weights.y * 0.28 +
        lattice.density * weights.z * 0.24 +
        corridor.density * weights.w * 0.26
    );
    density += recursive.density * fragmentGate * 0.55;
    density = max(density, 0.0);

    vec3 cool = vec3(0.04, 0.35, 3.4);
    vec3 warm = vec3(2.1, 0.18, 0.62);
    float angularMix = 0.5 + 0.5 * dot(direction, normalize(vec3(-0.6, 0.25, 0.76)));
    vec3 emission = mix(cool, warm, angularMix);
    emission *= 0.32 + 1.28 * radialCompression + 0.42 * shellInterference;
    emission += vec3(1.45, 0.22, 2.25) * spark * 0.65;
    emission += fragmentGate * (
        stellar.emission * weights.x * 0.36 +
        oceanic.emission * weights.y * 0.34 +
        lattice.emission * weights.z * 0.28 +
        corridor.emission * weights.w * 0.30
    );
    emission += recursive.emission * fragmentGate * 0.6;

    float outerFade = smoothstep(1.5, 0.5, radius);
    density *= outerFade;
    emission *= outerFade;

    return VolumeSample(emission, density);
}

#endif
