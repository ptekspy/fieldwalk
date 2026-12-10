#include "scenery.hpp"
#include <array>

namespace field {
void placeGrass(Mesh& mesh, const Terrain& ground, float x0, float z0, float size, Random& random) {
    const int attempts = static_cast<int>(size * size / 3.5f);
    for (int i = 0; i < attempts; ++i) {
        float x = x0 + size * random.fraction();
        float z = z0 + size * random.fraction();
        if (std::abs(x - ground.pathX(z)) < 1.15f) continue;
        float y = ground.height(x, z) - .012f;
        float angle = random.between(0, pi);
        float width = random.between(.025f, .065f);
        float height = random.between(.12f, .37f);
        Vec3 root{x, y, z};
        Vec3 half{std::cos(angle) * width, 0, std::sin(angle) * width};
        Vec3 tip{x + .045f, y + height, z + .018f};
        Colour green = blend({74, 110, 48}, {153, 165, 65}, random.fraction());
        mesh.triangle(root - half, tip, root + half, green);
    }
}

template<size_t sides>
static std::array<Vec3, sides> ring(Vec3 center, float rx, float rz, float angle) {
    std::array<Vec3, sides> result{};
    for (size_t i = 0; i < sides; ++i) {
        float turn = angle + (2 * pi * i) / sides;
        result[i] = center + Vec3{rx * std::cos(turn), 0, rz * std::sin(turn)};
    }
    return result;
}

template<size_t sides>
static void connect(Mesh& mesh, const std::array<Vec3, sides>& low,
                    const std::array<Vec3, sides>& high, Colour colour) {
    for (size_t i = 0; i < sides; ++i) {
        size_t next = (i + 1) % sides;
        mesh.quad(low[i], high[i], high[next], low[next], colour);
    }
}

static void pine(Mesh& mesh, Vec3 base, float height, float angle, Colour foliage) {
    float radius = height * .038f;
    auto foot = ring<5>(base, radius, radius, angle);
    auto stem = ring<5>(base + Vec3{0, height * .7f, 0}, radius * .6f, radius * .6f, angle);
    connect(mesh, foot, stem, {98, 78, 58});
    for (int tier = 0; tier < 3; ++tier) {
        float spread = height * (.285f - tier * .05f);
        float start = height * (.24f + tier * .19f);
        Vec3 bottom = base + Vec3{0, start, 0};
        auto branches = ring<7>(bottom, spread, spread, angle + tier * .2f);
        Vec3 tip = bottom + Vec3{0, height * (.44f - tier * .025f), 0};
        for (size_t j = 0; j < branches.size(); ++j) {
            Vec3 next = branches[(j + 1) % branches.size()];
            mesh.triangle(branches[j], tip, next, tint(foliage, 1 + tier * .045f));
            mesh.triangle(bottom, branches[j], next, tint(foliage, .72f));
        }
    }
}
void buildTrees(Mesh& mesh, std::vector<Obstacle>& trunks, const Terrain& ground, Random& random) {
    const std::array<Vec3, 7> groves{{
        {-19, 0, 31}, {29, 0, 56}, {69, 0, -32}, {-57, 0, -23},
        {1, 0, -71}, {-95, 0, 83}, {83, 0, 79}
    }};
    for (Vec3 center : groves) {
        for (int i = 0; i < 7; ++i) {
            float x = center.x + random.between(-9, 9);
            float z = center.z + random.between(-7, 7);
            float height = random.between(4, 8.8f);
            float y = ground.height(x, z) - .25f;
            float angle = random.between(0, 2 * pi);
            Colour foliage = blend({57, 101, 77}, {85, 129, 81}, random.fraction());
            pine(mesh, {x, y, z}, height, angle, foliage);
            trunks.push_back({x, z, height * .038f});
        }
    }
}
static void stone(Mesh& mesh, Vec3 p, float scale, Random& random) {
    float angle = random.between(0, 2 * pi);
    auto base = ring<6>(p, scale, scale * .75f, angle);
    Vec3 crest = p + Vec3{scale * .16f, scale * .72f, 0};
    auto top = ring<6>(crest, scale * .65f, scale * .49f, angle + .18f);
    Colour grey = blend({118, 124, 105}, {145, 144, 121}, random.fraction());
    for (Vec3& v : top) v.y += scale * random.between(-.17f, .17f);
    connect(mesh, base, top, grey);
    Vec3 peak = crest + Vec3{0, scale * .16f, 0};
    for (size_t i = 0; i < top.size(); ++i) {
        mesh.triangle(peak, top[(i + 1) % top.size()], top[i], grey);
    }
}
void buildStones(Mesh& mesh, std::vector<Obstacle>& obstacles, const Terrain& ground, Random& random) {
    const std::array<Vec3, 5> clusters{{
        {6, 0, 8}, {-14, 0, -17}, {43, 0, 12}, {-38, 0, 48}, {18, 0, -45}
    }};
    for (Vec3 center : clusters) {
        for (int i = 0; i < 4; ++i) {
            float x = center.x + random.between(-3, 3);
            float z = center.z + random.between(-3, 3);
            float scale = random.between(.4f, 1.45f);
            stone(mesh, {x, ground.height(x, z) - .15f, z}, scale, random);
            obstacles.push_back({x, z, scale * .85f});
        }
    }
}
}
