#include "scene/ChamberGenerator.h"

#include <cmath>

namespace aleph {

namespace {

constexpr float kPi = 3.14159265358979323846f;

std::uint32_t appendVertex(MeshData& mesh, const glm::vec3& position, const glm::vec3& normal) {
    mesh.vertices.push_back(MeshVertex{position, normal});
    return static_cast<std::uint32_t>(mesh.vertices.size() - 1);
}

void addTriangle(MeshData& mesh, std::uint32_t a, std::uint32_t b, std::uint32_t c) {
    mesh.indices.push_back(a);
    mesh.indices.push_back(b);
    mesh.indices.push_back(c);
}

void addQuad(MeshData& mesh, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& d, const glm::vec3& normal) {
    const auto ia = appendVertex(mesh, a, normal);
    const auto ib = appendVertex(mesh, b, normal);
    const auto ic = appendVertex(mesh, c, normal);
    const auto id = appendVertex(mesh, d, normal);
    addTriangle(mesh, ia, ib, ic);
    addTriangle(mesh, ia, ic, id);
}

glm::vec3 ringPoint(float radius, float angle, float y) {
    return glm::vec3(radius * std::cos(angle), y, radius * std::sin(angle));
}

}  // namespace

MeshData ChamberGenerator::build(const ChamberParameters& parameters) {
    MeshData mesh;

    const int sides = parameters.sides;
    const float chamberRadius = parameters.radius;
    const float innerFloorRadius = chamberRadius * 0.32f;
    const float lowerFloorY = -0.55f;
    const float outerFloorY = 0.0f;
    const float ceilingY = parameters.wallHeight;
    const float oculusRadius = parameters.oculusRadius;

    const auto floorCenter = appendVertex(mesh, glm::vec3(0.0f, lowerFloorY, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    std::vector<std::uint32_t> innerRing;
    std::vector<std::uint32_t> outerRing;
    std::vector<std::uint32_t> topRing;
    std::vector<std::uint32_t> oculusRing;
    innerRing.reserve(static_cast<std::size_t>(sides));
    outerRing.reserve(static_cast<std::size_t>(sides));
    topRing.reserve(static_cast<std::size_t>(sides));
    oculusRing.reserve(static_cast<std::size_t>(sides));

    for (int i = 0; i < sides; ++i) {
        const float angle = (2.0f * kPi * static_cast<float>(i)) / static_cast<float>(sides);
        innerRing.push_back(appendVertex(mesh, ringPoint(innerFloorRadius, angle, lowerFloorY), glm::vec3(0.0f, 1.0f, 0.0f)));
        outerRing.push_back(appendVertex(mesh, ringPoint(chamberRadius, angle, outerFloorY), glm::vec3(0.0f, 1.0f, 0.0f)));
        topRing.push_back(appendVertex(mesh, ringPoint(chamberRadius, angle, ceilingY), glm::normalize(glm::vec3(std::cos(angle), 0.0f, std::sin(angle)))));
        oculusRing.push_back(appendVertex(mesh, ringPoint(oculusRadius, angle, ceilingY), glm::vec3(0.0f, -1.0f, 0.0f)));
    }

    for (int i = 0; i < sides; ++i) {
        const int next = (i + 1) % sides;

        addTriangle(mesh, floorCenter, innerRing[next], innerRing[i]);
        addTriangle(mesh, innerRing[i], innerRing[next], outerRing[next]);
        addTriangle(mesh, innerRing[i], outerRing[next], outerRing[i]);

        const glm::vec3 p0 = mesh.vertices[outerRing[i]].position;
        const glm::vec3 p1 = mesh.vertices[outerRing[next]].position;
        const glm::vec3 p2 = mesh.vertices[topRing[next]].position;
        const glm::vec3 p3 = mesh.vertices[topRing[i]].position;
        const glm::vec3 edgeA = p1 - p0;
        const glm::vec3 edgeB = p3 - p0;
        const glm::vec3 wallNormal = glm::normalize(glm::cross(edgeA, edgeB));
        addQuad(mesh, p0, p1, p2, p3, wallNormal);

        addTriangle(mesh, oculusRing[i], topRing[next], topRing[i]);
        addTriangle(mesh, oculusRing[i], oculusRing[next], topRing[next]);
    }

    return mesh;
}

}  // namespace aleph
