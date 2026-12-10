#pragma once
#include "../math/vector.hpp"
#include <cstdint>

namespace field {
struct Colour {
    float r, g, b;
};
inline Colour blend(Colour a, Colour b, float t) {
    return {lerp(a.r, b.r, t), lerp(a.g, b.g, t), lerp(a.b, b.b, t)};
}
inline Colour tint(Colour c, float intensity) {
    return {c.r * intensity, c.g * intensity, c.b * intensity};
}
inline std::uint32_t pixel(Colour c) {
    auto channel = [](float f) {
        return static_cast<std::uint32_t>(std::clamp(f, 0.0f, 255.0f) + .5f);
    };
    return 0xff000000u | (channel(c.r) << 16) | (channel(c.g) << 8) | channel(c.b);
}
}
