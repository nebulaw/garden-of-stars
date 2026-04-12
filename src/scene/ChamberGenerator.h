#pragma once

#include "graphics/Mesh.h"

namespace aleph {

struct ChamberParameters {
    float radius = 6.5f;
    float wallHeight = 5.8f;
    float oculusRadius = 1.8f;
    int sides = 8;
};

class ChamberGenerator {
public:
    static MeshData build(const ChamberParameters& parameters = {});
};

}  // namespace aleph
