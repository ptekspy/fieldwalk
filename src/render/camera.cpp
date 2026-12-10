#include "camera.hpp"

namespace field {
Camera::Camera(Pose pose, int width, int height) : origin_(pose.eye) {
    float sy = std::sin(pose.yaw);
    float cy = std::cos(pose.yaw);
    float cp = std::cos(pose.pitch);
    float sp = std::sin(pose.pitch);
    right_ = {cy, 0, -sy};
    forward_ = {sy * cp, sp, cy * cp};
    up_ = cross(forward_, right_);
    centerX_ = width * .5f;
    centerY_ = height * .5f;
    focal_ = centerY_ / std::tan(65.f * pi / 360);
    float halfX = centerX_ / focal_;
    float halfY = centerY_ / focal_;
    planes_ = {{
        {{0, 0, 1}, -.075f},
        {{0, 0, -1}, 320},
        {{1, 0, halfX}, 0},
        {{-1, 0, halfX}, 0},
        {{0, 1, halfY}, 0},
        {{0, -1, halfY}, 0}
    }};
    for (size_t i = 0; i < planes_.size(); ++i) {
        Vec3 n = planes_[i].normal;
        worldNormals_[i] = right_ * n.x + up_ * n.y + forward_ * n.z;
    }
}
Vec3 Camera::toDirection(Vec3 direction) const {
    return {dot(direction, right_), dot(direction, up_), dot(direction, forward_)};
}
Vec3 Camera::toView(Vec3 point) const {
    return toDirection(point - origin_);
}
ScreenPoint Camera::project(Vec3 p) const {
    float inverse = 1 / p.z;
    return {centerX_ + p.x * focal_ * inverse, centerY_ - p.y * focal_ * inverse, inverse};
}
bool Camera::visible(const Box& box) const {
    Vec3 center = box.center() - origin_;
    Vec3 extent = box.extent();
    for (size_t i = 0; i < planes_.size(); ++i) {
        Vec3 n = worldNormals_[i];
        float spread = std::abs(n.x) * extent.x + std::abs(n.y) * extent.y + std::abs(n.z) * extent.z;
        if (dot(n, center) + planes_[i].offset < -spread) return false;
    }
    return true;
}
}
