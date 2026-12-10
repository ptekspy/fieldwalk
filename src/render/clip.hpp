#pragma once
#include "camera.hpp"

namespace field {
struct Polygon {
    // Clipping a triangle against six half-spaces adds at most six vertices.
    std::array<Vec3, 9> vertices{};
    int count = 0;
};
Polygon clipTriangle(Vec3 a, Vec3 b, Vec3 c, const Camera& camera);
}
