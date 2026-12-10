#include "terrain.hpp"
#include "noise.hpp"

namespace field {
Terrain::Terrain(std::uint32_t seed) : seed_(seed) {
    for (int z = 0; z <= cells; ++z) {
        for (int x = 0; x <= cells; ++x) {
            float wx = x * spacing - halfSize;
            float wz = z * spacing - halfSize;
            float broad = valueNoise(wx / 68, wz / 68, seed);
            float small = valueNoise(wx / 24, wz / 24, seed + 1);
            float edge = std::max(std::abs(wx), std::abs(wz));
            float rim = smoothstep(68, 142, edge);
            samples_[z * stride + x] = broad * 5 + small * 1.3f + rim * (5 + broad * 13);
        }
    }
}
Vec3 Terrain::vertex(int x, int z) const {
    return {float(x * spacing - halfSize), samples_[z * stride + x], float(z * spacing - halfSize)};
}
float Terrain::height(float x, float z) const {
    float gridX = std::clamp((x + halfSize) / spacing, 0.0f, float(cells));
    float gridZ = std::clamp((z + halfSize) / spacing, 0.0f, float(cells));
    int col = std::min(int(gridX), cells - 1);
    int row = std::min(int(gridZ), cells - 1);
    float u = gridX - col;
    float v = gridZ - row;
    float a = samples_[row * stride + col];
    float b = samples_[row * stride + col + 1];
    float c = samples_[(row + 1) * stride + col];
    float d = samples_[(row + 1) * stride + col + 1];
    // Use the same diagonal as appendCells so feet follow the visible triangles.
    if (u + v <= 1) return a + u * (b - a) + v * (c - a);
    return d + (1 - u) * (c - d) + (1 - v) * (b - d);
}
float Terrain::pathX(float z) const {
    return 2 + 5 * std::sin(z * .063f) + 8 * std::sin(z * .021f);
}
Colour Terrain::surface(Vec3 p) const {
    float moisture = valueNoise(p.x / 32, p.z / 32, seed_ + 2);
    float scatter = valueNoise(p.x / 6, p.z / 6, seed_ + 4);
    Colour grass = blend({137, 154, 85}, {95, 135, 78}, moisture);
    grass = tint(grass, .94f + .1f * scatter);
    float distance = std::abs(p.x - pathX(p.z));
    float trail = 1 - smoothstep(.5f, 3.5f, distance);
    return blend(grass, {176, 159, 104}, trail * .78f);
}
void Terrain::appendCells(Mesh& mesh, int x0, int z0, int count) const {
    for (int z = z0; z < z0 + count; ++z) {
        for (int x = x0; x < x0 + count; ++x) {
            Vec3 a = vertex(x, z);
            Vec3 b = vertex(x + 1, z);
            Vec3 c = vertex(x, z + 1);
            Vec3 d = vertex(x + 1, z + 1);
            mesh.triangle(a, c, b, surface((a + b + c) * (1.f / 3)));
            mesh.triangle(d, b, c, surface((d + b + c) * (1.f / 3)));
        }
    }
}
}
