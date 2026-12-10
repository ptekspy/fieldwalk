#include "noise.hpp"
#include "../math/vector.hpp"

namespace field {
std::uint32_t coordinateHash(int x, int z, std::uint32_t salt) {
    std::uint32_t bits = static_cast<std::uint32_t>(x) * 0x9e3779b9u;
    bits ^= static_cast<std::uint32_t>(z) * 0x85ebca6bu;
    bits ^= salt;
    bits ^= bits >> 16;
    bits *= 0x7feb352du;
    bits ^= bits >> 15;
    bits *= 0x846ca68bu;
    return bits ^ (bits >> 16);
}

static float corner(int x, int z, std::uint32_t salt) {
    return (coordinateHash(x, z, salt) >> 8) / 16777216.0f;
}
float valueNoise(float x, float z, std::uint32_t salt) {
    int ix = static_cast<int>(std::floor(x));
    int iz = static_cast<int>(std::floor(z));
    float tx = smoothstep(0, 1, x - ix);
    float tz = smoothstep(0, 1, z - iz);
    float a = lerp(corner(ix, iz, salt), corner(ix + 1, iz, salt), tx);
    float b = lerp(corner(ix, iz + 1, salt), corner(ix + 1, iz + 1, salt), tx);
    return lerp(a, b, tz);
}
Random::Random(std::uint32_t seed) : state_(seed ? seed : 1u) {}
float Random::fraction() {
    state_ ^= state_ << 13;
    state_ ^= state_ >> 17;
    state_ ^= state_ << 5;
    return (state_ >> 8) / 16777216.0f;
}
float Random::between(float low, float high) {
    return lerp(low, high, fraction());
}
}
