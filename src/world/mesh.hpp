#pragma once
#include "../render/colour.hpp"
#include <vector>
#include <utility>

namespace field {
struct Box {
    Vec3 low, high;
    void include(Vec3 point);
    Vec3 center() const;
    Vec3 extent() const;
};
struct Face {
    Vec3 a, b, c;
    Colour lit;
};
class Mesh {
public:
    void triangle(Vec3 a, Vec3 b, Vec3 c, Colour colour);
    void quad(Vec3 a, Vec3 b, Vec3 c, Vec3 d, Colour colour);
    const std::vector<Face>& faces() const { return faces_; }
    std::vector<Face> takeFaces() && { return std::move(faces_); }
    const Box& bounds() const { return bounds_; }
private:
    std::vector<Face> faces_;
    Box bounds_{};
};
}
