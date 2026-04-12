#ifndef ALEPH_RECURSIVE_MAP_GLSL
#define ALEPH_RECURSIVE_MAP_GLSL

struct RecursiveSample {
    vec3 emission;
    float density;
};

mat2 alephRotation(float angle) {
    float c = cos(angle);
    float s = sin(angle);
    return mat2(c, -s, s, c);
}

vec3 recursiveTransform(vec3 p, float time) {
    float r2 = max(dot(p, p), 0.045);
    vec3 q = p / r2;
    q.xz = alephRotation(0.42 + time * 0.03) * q.xz;
    q.xy = alephRotation(-0.31) * q.xy;
    q = q * 0.72 + vec3(0.0, 0.06, 0.18);
    q += 0.08 * sin(vec3(q.z, q.x, q.y) * 2.7 + vec3(0.0, 1.3, 2.1));
    return q;
}

RecursiveSample sampleRecursiveContainment(vec3 local, float radius, float time) {
    vec3 q = local;
    float accumulatedDensity = 0.0;
    vec3 accumulatedEmission = vec3(0.0);
    float weight = 1.0;

    for (int i = 0; i < 4; ++i) {
        q = recursiveTransform(q, time);

        vec3 chamber = abs(q) - vec3(0.22, 0.12, 0.42);
        float wall = max(chamber.x, chamber.y);
        float corridor = exp(-20.0 * abs(wall)) * exp(-8.0 * abs(chamber.z));
        float chamberPulse = 0.5 + 0.5 * sin(8.0 * q.z + float(i) * 0.7 + time * 0.2);

        accumulatedDensity += weight * corridor * (0.45 + 0.55 * chamberPulse);
        accumulatedEmission += weight * corridor * mix(
            vec3(0.34, 0.52, 1.15),
            vec3(1.08, 0.86, 0.62),
            chamberPulse
        );

        weight *= 0.45;
    }

    float radialGate = smoothstep(1.2, 0.05, radius);

    RecursiveSample sampleValue;
    sampleValue.density = accumulatedDensity * radialGate * 0.42;
    sampleValue.emission = accumulatedEmission * radialGate * 0.24;
    return sampleValue;
}

#endif
