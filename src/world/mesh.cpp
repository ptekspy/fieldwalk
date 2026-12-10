#include "mesh.hpp"

namespace field {
void Box::include(Vec3 point) {
    low.x = std::min(low.x, point.x);
    low.y = std::min(low.y, point.y);
    low.z = std::min(low.z, point.z);
    high.x = std::max(high.x, point.x);
    high.y = std::max(high.y, point.y);
    high.z = std::max(high.z, point.z);
}
Vec3 Box::center() const {
    return (low + high) * .5f;
}
Vec3 Box::extent() const {
    return (high - low) * .5f;
}
void Mesh::triangle(Vec3 a, Vec3 b, Vec3 c, Colour colour) {
    Vec3 normal = unit(cross(b - a, c - a));
    static const Vec3 sun = unit({-.55f, .8f, .32f});
    float diffuse = std::max(0.0f, dot(normal, sun));
    Colour lit = tint(colour, .73f + .32f * diffuse);
    if (faces_.empty()) bounds_ = {a, a};
    bounds_.include(a);
    bounds_.include(b);
    bounds_.include(c);
    faces_.push_back({a, b, c, lit});
}
void Mesh::quad(Vec3 a, Vec3 b, Vec3 c, Vec3 d, Colour colour) {
    triangle(a, b, c, colour);
    triangle(a, c, d, colour);
}
}
