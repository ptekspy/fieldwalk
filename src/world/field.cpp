#include "field.hpp"

namespace field {
static Mesh makeScenery(const Terrain& terrain, std::vector<Obstacle>& obstacles, std::uint32_t seed) {
    Mesh mesh;
    Random trees(seed + 11);
    Random rocks(seed + 13);
    buildTrees(mesh, obstacles, terrain, trees);
    buildStones(mesh, obstacles, terrain, rocks);
    return mesh;
}
Field::Field(std::uint32_t seed)
    : terrain_(seed), scenery_(makeScenery(terrain_, obstacles_, seed)) {
    constexpr int tileCells = 8;
    constexpr int tileWidth = tileCells * Terrain::spacing;
    static_assert(Terrain::cells % tileCells == 0);
    for (int z = 0; z < Terrain::cells; z += tileCells) {
        for (int x = 0; x < Terrain::cells; x += tileCells) {
            Tile tile;
            terrain_.appendCells(tile.ground, x, z, tileCells);
            Random grass(coordinateHash(x, z, seed + 19));
            float startX = float(x * Terrain::spacing - Terrain::halfSize);
            float startZ = float(z * Terrain::spacing - Terrain::halfSize);
            placeGrass(tile.grass, terrain_, startX, startZ, tileWidth, grass);
            tiles_.push_back(std::move(tile));
        }
    }
}
Vec3 Field::constrain(Vec3 position, float radius) const {
    float limit = Terrain::halfSize - radius;
    position.x = std::clamp(position.x, -limit, limit);
    position.z = std::clamp(position.z, -limit, limit);
    for (int pass = 0; pass < 3; ++pass) {
        bool contact = false;
        for (const Obstacle& obstacle : obstacles_) {
            float dx = position.x - obstacle.x;
            float dz = position.z - obstacle.z;
            float minDistance = radius + obstacle.radius;
            float lengthSq = dx * dx + dz * dz;
            if (lengthSq >= minDistance * minDistance) continue;
            if (lengthSq < .000001f) {
                position.x = obstacle.x + minDistance;
            } else {
                float factor = minDistance / std::sqrt(lengthSq);
                position.x = obstacle.x + dx * factor;
                position.z = obstacle.z + dz * factor;
            }
            contact = true;
        }
        if (!contact) break;
    }
    position.y = terrain_.height(position.x, position.z);
    return position;
}
}
