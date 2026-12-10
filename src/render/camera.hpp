#pragma once
#include "../game/walker.hpp"
#include <array>

namespace field {
struct Plane {
    Vec3 normal;
    float offset;
    float distance(Vec3 p) const { return dot(normal, p) + offset; }
};
struct ScreenPoint {
    float x, y, inverseZ;
};
class Camera {
public:
    Camera(Pose pose, int width, int height);
    Vec3 toView(Vec3 p) const;
    Vec3 toDirection(Vec3 worldDirection) const;
    ScreenPoint project(Vec3 p) const;
    bool visible(const Box& box) const;
    const std::array<Plane, 6>& planes() const { return planes_; }
    Vec3 eye() const { return origin_; }
    float focal() const { return focal_; }
    Vec3 forward() const { return forward_; }
    Vec3 up() const { return up_; }
    Vec3 right() const { return right_; }
private:
    Vec3 origin_, right_, up_, forward_;
    float centerX_, centerY_, focal_;
    std::array<Plane, 6> planes_;
    std::array<Vec3, 6> worldNormals_;
};
}
