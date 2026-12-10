#include "sky.hpp"

namespace field {
static void drawSun(Frame& frame, const Camera& camera) {
    Vec3 direction = camera.toDirection(unit({-.56f, .39f, 1}));
    if (direction.z <= .05f) return;
    ScreenPoint center = camera.project(direction);
    float radius = camera.focal() * .03f / direction.z;
    int top = std::max(0, int(center.y - radius));
    int bottom = std::min(frame.height() - 1, int(center.y + radius));
    for (int y = top; y <= bottom; ++y) {
        float dy = y + .5f - center.y;
        float inside = radius * radius - dy * dy;
        if (inside <= 0) continue;
        float span = std::sqrt(inside);
        int start = std::max(0, int(std::ceil(center.x - span - .5f)));
        int end = std::min(frame.width() - 1, int(std::floor(center.x + span - .5f)));
        if (start <= end) std::fill(frame.row(y) + start, frame.row(y) + end + 1, 0xffffedc1u);
    }
}
void paintSky(Frame& frame, const Camera& camera) {
    for (int y = 0; y < frame.height(); ++y) {
        float vertical = (frame.height() * .5f - y - .5f) / camera.focal();
        float elevation = camera.forward().y + camera.up().y * vertical;
        float strength = smoothstep(-.04f, .9f, elevation);
        Colour sky = blend({216, 223, 194}, {111, 170, 202}, strength);
        std::fill_n(frame.row(y), frame.width(), pixel(sky));
    }
    drawSun(frame, camera);
    // Project a continuous, world-aligned silhouette for the land beyond the playable field.
    for (int x = 0; x < frame.width(); ++x) {
        float offset = (x + .5f - frame.width() * .5f) / camera.focal();
        float azimuth = std::atan2(camera.forward().x, camera.forward().z) + std::atan(offset);
        float hills = .075f + .033f * std::sin(4 * azimuth) + .021f * std::cos(9 * azimuth);
        float nearHills = .033f + .017f * std::cos(6 * azimuth - .4f);
        auto surfaceRow = [&](float slope) {
            float target = slope * std::sqrt(1 + offset * offset);
            float vertical = (target - camera.forward().y) / camera.up().y;
            return std::clamp(int(frame.height() * .5f - vertical * camera.focal()), 0, frame.height());
        };
        int farRow = surfaceRow(hills);
        int nearRow = surfaceRow(nearHills);
        for (int y = farRow; y < nearRow; ++y) frame.row(y)[x] = 0xff9caf9du;
        for (int y = nearRow; y < frame.height(); ++y) frame.row(y)[x] = 0xff859e87u;
    }
}
}
