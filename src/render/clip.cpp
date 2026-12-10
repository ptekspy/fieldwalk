#include "clip.hpp"

namespace field {
static Polygon cut(const Polygon& polygon, Plane plane) {
    Polygon result;
    Vec3 previous = polygon.vertices[polygon.count - 1];
    float before = plane.distance(previous);
    for (int i = 0; i < polygon.count; ++i) {
        Vec3 current = polygon.vertices[i];
        float after = plane.distance(current);
        if ((before < 0 && after > 0) || (before > 0 && after < 0)) {
            float t = before / (before - after);
            result.vertices[result.count++] = previous + (current - previous) * t;
        }
        if (after >= 0) result.vertices[result.count++] = current;
        previous = current;
        before = after;
    }
    return result;
}
Polygon clipTriangle(Vec3 a, Vec3 b, Vec3 c, const Camera& camera) {
    Polygon polygon;
    polygon.vertices[0] = a;
    polygon.vertices[1] = b;
    polygon.vertices[2] = c;
    polygon.count = 3;
    for (const Plane& plane : camera.planes()) {
        int outside = 0;
        for (int i = 0; i < polygon.count; ++i) {
            outside += plane.distance(polygon.vertices[i]) < 0;
        }
        if (outside == polygon.count) return {};
        if (outside > 0) polygon = cut(polygon, plane);
        if (polygon.count < 3) return {};
    }
    return polygon;
}
}
