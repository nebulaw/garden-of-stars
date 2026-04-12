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

    float radialCore = exp(-2.8 * radius * radius);
    float shellInterference = softShells(radius, 18.0, 3.2) * exp(-1.25 * radius);
    float directional = 0.55 + 0.45 * pow(max(dot(localDir, normalize(vec3(0.45, 0.82, -0.32))), 0.0), 2.0);
    float harmonic = 0.5 + 0.5 * sin(5.0 * local.x - 3.5 * local.z + 1.7 * local.y + time * 0.35);
    float spark = smoothstep(0.982, 0.998, hash13(floor(local * 7.5)));

    WorldFragmentSample stellar = stellarWorld(local, radius);
    WorldFragmentSample oceanic = oceanicWorld(local, radius, time);
    WorldFragmentSample lattice = latticeWorld(local, radius);
    WorldFragmentSample corridor = corridorWorld(local, radius);
    RecursiveSample recursive = sampleRecursiveContainment(local, radius, time);

    float density = radialCore * (0.55 + 0.45 * harmonic);
    density += 0.18 * shellInterference;
    density *= directional;
    density += spark * 0.12 * exp(-4.0 * radius);
    density += stellar.density * weights.x;
    density += oceanic.density * weights.y;
    density += lattice.density * weights.z;
    density += corridor.density * weights.w;
    density += recursive.density;
    density = max(density, 0.0);

    vec3 cool = vec3(0.04, 0.35, 3.4);
    vec3 warm = vec3(2.1, 0.18, 0.62);
    float angularMix = 0.5 + 0.5 * dot(direction, normalize(vec3(-0.6, 0.25, 0.76)));
    vec3 emission = mix(cool, warm, angularMix);
    emission *= 0.42 + 1.1 * radialCore + 0.55 * shellInterference;
    emission += vec3(1.45, 0.22, 2.25) * spark * 0.65;
    emission += stellar.emission * weights.x;
    emission += oceanic.emission * weights.y;
    emission += lattice.emission * weights.z;
    emission += corridor.emission * weights.w;
    emission += recursive.emission;

    float outerFade = smoothstep(1.5, 0.5, radius);
    density *= outerFade;
    emission *= outerFade;

    return VolumeSample(emission, density);
}

#endif
