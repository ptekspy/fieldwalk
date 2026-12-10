#pragma once
#include "scenery.hpp"
#include "spatial_mesh.hpp"

namespace field {
struct Tile {
    Mesh ground;
    Mesh grass;
};
class Field {
public:
    explicit Field(std::uint32_t seed);
    Vec3 constrain(Vec3 position, float radius) const;
    const Terrain& terrain() const { return terrain_; }
    const std::vector<Tile>& tiles() const { return tiles_; }
    const SpatialMesh& scenery() const { return scenery_; }
private:
    Terrain terrain_;
    std::vector<Tile> tiles_;
    std::vector<Obstacle> obstacles_;
    SpatialMesh scenery_;
};
}
