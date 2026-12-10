#pragma once
#include "../world/field.hpp"

namespace field {
struct Input {
    float forward = 0;
    float sideways = 0;
    float turn = 0;
    float tilt = 0;
};
struct Pose {
    Vec3 eye;
    float yaw;
    float pitch;
};
class Walker {
public:
    explicit Walker(const Field& world);
    void walk(const Field& world, const Input& input, float dt);
    void look(float yawDelta, float pitchDelta);
    Pose camera() const;
private:
    Vec3 feet_{};
    float yaw_ = 0;
    float pitch_ = -.09f;
};
}
