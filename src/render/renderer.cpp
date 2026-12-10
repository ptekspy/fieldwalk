#include "renderer.hpp"
#include "clip.hpp"
#include "sky.hpp"

namespace field {
void Renderer::drawFace(const Face& face, const Camera& camera, RenderStats& stats) {
    Vec3 a = camera.toView(face.a);
    Vec3 b = camera.toView(face.b);
    Vec3 c = camera.toView(face.c);
    Polygon polygon = clipTriangle(a, b, c, camera);
    if (polygon.count < 3) return;
    float fog = .60f * smoothstep(30, 165, (a.z + b.z + c.z) / 3);
    auto colour = pixel(blend(face.lit, {174, 192, 164}, fog));
    ScreenPoint start = camera.project(polygon.vertices[0]);
    ScreenPoint previous = camera.project(polygon.vertices[1]);
    for (int i = 2; i < polygon.count; ++i) {
        ScreenPoint next = camera.project(polygon.vertices[i]);
        frame_.draw(start, previous, next, colour);
        previous = next;
        ++stats.triangles;
    }
}
void Renderer::drawNode(const SpatialMesh& mesh, int index, const Camera& camera, RenderStats& stats) {
    const MeshNode& node = mesh.node(index);
    if (!camera.visible(node.bounds)) return;
    if (node.left >= 0) {
        drawNode(mesh, node.left, camera, stats);
        drawNode(mesh, node.right, camera, stats);
        return;
    }
    for (int i = node.first; i < node.first + node.count; ++i) {
        drawFace(mesh.face(i), camera, stats);
    }
}
RenderStats Renderer::render(const Field& field, Pose pose) {
    RenderStats stats;
    Camera camera(pose, frame_.width(), frame_.height());
    frame_.resetDepth();
    paintSky(frame_, camera);
    for (const Tile& tile : field.tiles()) {
        if (camera.visible(tile.ground.bounds())) {
            ++stats.tiles;
            for (const Face& face : tile.ground.faces()) drawFace(face, camera, stats);
        }
        const Box& bounds = tile.grass.bounds();
        float dx = std::clamp(pose.eye.x, bounds.low.x, bounds.high.x) - pose.eye.x;
        float dz = std::clamp(pose.eye.z, bounds.low.z, bounds.high.z) - pose.eye.z;
        if (dx * dx + dz * dz > grassRadius * grassRadius) continue;
        if (!camera.visible(bounds)) continue;
        for (const Face& blade : tile.grass.faces()) {
            float bx = blade.a.x - pose.eye.x;
            float bz = blade.a.z - pose.eye.z;
            if (bx * bx + bz * bz > grassRadius * grassRadius) continue;
            drawFace(blade, camera, stats);
            ++stats.blades;
        }
    }
    if (!field.scenery().empty()) drawNode(field.scenery(), 0, camera, stats);
    return stats;
}
}
