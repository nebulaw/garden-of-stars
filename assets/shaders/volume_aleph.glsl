#ifndef ALEPH_VOLUME_ALEPH_GLSL
#define ALEPH_VOLUME_ALEPH_GLSL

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
    float shells = 0.5 + 0.5 * cos(radius * frequency);
    return pow(shells, sharpness);
}

VolumeSample sampleAlephField(vec3 position, vec3 direction, vec3 center, float time) {
    vec3 local = position - center;
    float radius = length(local);
    vec3 localDir = radius > 1e-4 ? local / radius : vec3(0.0, 1.0, 0.0);

    float radialCore = exp(-2.8 * radius * radius);
    float shellInterference = softShells(radius, 18.0, 3.2) * exp(-1.25 * radius);
    float directional = 0.55 + 0.45 * pow(max(dot(localDir, normalize(vec3(0.45, 0.82, -0.32))), 0.0), 2.0);
    float harmonic = 0.5 + 0.5 * sin(5.0 * local.x - 3.5 * local.z + 1.7 * local.y + time * 0.35);
    float spark = step(0.992, hash13(floor(local * 7.5)));

    float density = radialCore * (0.55 + 0.45 * harmonic);
    density += 0.18 * shellInterference;
    density *= directional;
    density += spark * 0.12 * exp(-4.0 * radius);
    density = max(density, 0.0);

    vec3 cool = vec3(0.20, 0.42, 1.10);
    vec3 warm = vec3(1.25, 0.78, 0.28);
    float angularMix = 0.5 + 0.5 * dot(direction, normalize(vec3(-0.6, 0.25, 0.76)));
    vec3 emission = mix(cool, warm, angularMix);
    emission *= 0.28 + 1.25 * radialCore + 0.55 * shellInterference;
    emission += vec3(0.65, 0.82, 1.55) * spark * 0.8;

    return VolumeSample(emission, density);
}

#endif
