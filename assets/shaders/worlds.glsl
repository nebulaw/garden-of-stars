#ifndef ALEPH_WORLDS_GLSL
#define ALEPH_WORLDS_GLSL

struct WorldFragmentSample {
    vec3 emission;
    float density;
};

struct WorldBlendWeights {
    float stellar;
    float oceanic;
    float lattice;
    float cellular;
    float corridor;
};

float hash31(vec3 p) {
    p = fract(p * vec3(0.1031, 0.11369, 0.13787));
    p += dot(p, p.yxz + 19.19);
    return fract((p.x + p.y) * p.z);
}

WorldBlendWeights angularWeights(vec3 direction) {
    vec3 d = normalize(direction);
    vec4 scoresA = vec4(
        dot(d, normalize(vec3(-0.78, 0.36, 0.51))),
        dot(d, normalize(vec3(0.18, -0.22, 0.96))),
        dot(d, normalize(vec3(0.92, 0.08, -0.28))),
        dot(d, normalize(vec3(0.36, -0.88, 0.30)))
    );
    float scoreB = dot(d, normalize(vec3(-0.26, 0.94, -0.19)));

    scoresA = exp(3.0 * scoresA);
    scoreB = exp(3.0 * scoreB);
    float normalizer = max(dot(scoresA, vec4(1.0)) + scoreB, 1e-5);

    WorldBlendWeights weights;
    weights.stellar = scoresA.x / normalizer;
    weights.oceanic = scoresA.y / normalizer;
    weights.lattice = scoresA.z / normalizer;
    weights.cellular = scoresA.w / normalizer;
    weights.corridor = scoreB / normalizer;
    return weights;
}

WorldFragmentSample stellarWorld(vec3 local, float radius) {
    vec3 cell = floor(local * 8.0);
    float spark = smoothstep(0.972, 0.998, hash31(cell));
    float shell = exp(-2.0 * radius) * (0.35 + 0.65 * spark);
    float veil = 0.5 + 0.5 * sin(14.0 * radius - local.y * 2.0);

    WorldFragmentSample sampleValue;
    sampleValue.density = shell * (0.15 + 0.85 * veil);
    sampleValue.emission = vec3(0.15, 2.8, 1.55) * (0.22 + 1.1 * spark) * exp(-1.45 * radius);
    return sampleValue;
}

WorldFragmentSample oceanicWorld(vec3 local, float radius, float time) {
    float lamina = 0.5 + 0.5 * sin(local.y * 18.0 + local.x * 1.4 + time * 1.24);
    float crossCurrent = 0.5 + 0.5 * sin(local.z * 9.5 - local.x * 5.8 - time * 0.35);
    float undertow = 0.5 + 0.5 * sin(local.x * 3.0 + local.z * 2.0 - time * 0.18);
    float crest = smoothstep(0.62, 0.98, lamina) * (0.55 + 0.45 * crossCurrent);
    float trough = pow(1.0 - lamina, 1.6) * 0.35 * undertow;
    float band = crest + trough;

    WorldFragmentSample sampleValue;
    sampleValue.density = exp(-0.95 * radius) * 0.82 * band;
    sampleValue.emission = mix(vec3(0.02, 0.24, 1.7), vec3(0.16, 1.75, 1.15), crest) * (0.34 + 0.9 * band);
    return sampleValue;
}

WorldFragmentSample latticeWorld(vec3 local, float radius) {
    vec3 q = abs(fract(local * 3.8 + 0.5) - 0.5);
    vec3 beams = smoothstep(vec3(0.09), vec3(0.015), q);
    float grid = max(max(beams.x, beams.y), beams.z);
    float terraces = 0.5 + 0.5 * sin(local.y * 15.0);

    WorldFragmentSample sampleValue;
    sampleValue.density = exp(-0.9 * radius) * grid * (0.3 + 0.7 * terraces);
    sampleValue.emission = vec3(1.55, 0.08, 0.52) * grid * (0.26 + 0.52 * terraces);
    return sampleValue;
}

WorldFragmentSample cellularWorld(vec3 local, float radius, float time) {
    vec3 scaled = local * 5.6;
    vec3 cell = fract(scaled) - 0.5;
    vec3 id = floor(scaled);
    float nucleus = smoothstep(0.16, 0.02, length(cell));
    float membrane = exp(-24.0 * abs(length(cell.xy) - 0.28)) * (0.35 + 0.65 * smoothstep(0.4, -0.4, cell.z));
    float pulse = 0.5 + 0.5 * sin(dot(id, vec3(0.7, 1.1, 1.3)) + time * 0.55);

    WorldFragmentSample sampleValue;
    sampleValue.density = exp(-1.0 * radius) * (0.32 * membrane + 0.48 * nucleus * pulse);
    sampleValue.emission = mix(vec3(0.14, 1.25, 0.58), vec3(1.38, 1.05, 0.22), pulse) * (0.22 * membrane + 0.46 * nucleus);
    return sampleValue;
}

WorldFragmentSample corridorWorld(vec3 local, float radius) {
    vec3 folded = local;
    float corridor = 0.0;
    float scale = 1.0;
    for (int i = 0; i < 5; ++i) {
        folded = abs(folded) - vec3(0.36, 0.20, 0.52);
        float hall = max(abs(folded.x) - 0.03, abs(folded.y) - 0.08);
        float lane = exp(-18.0 * abs(hall)) * exp(-8.0 * abs(folded.z));
        corridor += lane / scale;
        folded = folded.zxy * 2.1;
        scale *= 2.5;
    }

    WorldFragmentSample sampleValue;
    sampleValue.density = corridor * exp(-0.75 * radius) * 0.42;
    sampleValue.emission = vec3(1.25, 0.24, 1.75) * corridor * 0.36;
    return sampleValue;
}

#endif
