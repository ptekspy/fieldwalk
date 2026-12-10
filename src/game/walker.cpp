#include "walker.hpp"

namespace field {
Walker::Walker(const Field& world) {
    feet_ = world.constrain({0, 0, -6}, .26f);
}
void Walker::look(float yawDelta, float pitchDelta) {
    yaw_ = std::remainder(yaw_ + yawDelta, 2 * pi);
    pitch_ = std::clamp(pitch_ + pitchDelta, -1.45f, 1.45f);
}
void Walker::walk(const Field& world, const Input& input, float dt) {
    look(input.turn * 1.7f * dt, input.tilt * 1.25f * dt);
    float forward = input.forward;
    float sideways = input.sideways;
    float length = std::hypot(forward, sideways);
    if (length == 0) return;
    float step = 3.2f * dt / std::max(1.0f, length);
    float sine = std::sin(yaw_);
    float cosine = std::cos(yaw_);
    Vec3 desired = feet_;
    desired.x += (sideways * cosine + forward * sine) * step;
    desired.z += (forward * cosine - sideways * sine) * step;
    feet_ = world.constrain(desired, .26f);
}
Pose Walker::camera() const {
    return {feet_ + Vec3{0, 1.65f, 0}, yaw_, pitch_};
}
}
