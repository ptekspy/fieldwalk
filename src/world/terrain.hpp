#pragma once
#include "mesh.hpp"
#include <array>
#include <cstdint>

namespace field {
class Terrain {
public:
    static constexpr int cells = 96;
    static constexpr int spacing = 3;
    static constexpr int halfSize = cells * spacing / 2;
    explicit Terrain(std::uint32_t seed);
    float height(float x, float z) const;
    void appendCells(Mesh& mesh, int x0, int z0, int count) const;
    float pathX(float z) const;
private:
    static constexpr int stride = cells + 1;
    std::array<float, stride * stride> samples_;
    std::uint32_t seed_;
    Vec3 vertex(int x, int z) const;
    Colour surface(Vec3 point) const;
};
}
