#pragma once
#include <cstdint>

namespace field {
std::uint32_t coordinateHash(int x, int z, std::uint32_t salt);
float valueNoise(float x, float z, std::uint32_t salt);

class Random {
public:
    explicit Random(std::uint32_t seed);
    float fraction();
    float between(float low, float high);
private:
    std::uint32_t state_;
};
}
