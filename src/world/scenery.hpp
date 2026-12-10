#pragma once
#include "noise.hpp"
#include "terrain.hpp"
#include <vector>

namespace field {
struct Obstacle {
    float x, z, radius;
};
void placeGrass(Mesh& mesh, const Terrain& ground, float x0, float z0, float size, Random& random);
void buildTrees(Mesh& mesh, std::vector<Obstacle>& trunks, const Terrain& ground, Random& random);
void buildStones(Mesh& mesh, std::vector<Obstacle>& stones, const Terrain& ground, Random& random);
}
