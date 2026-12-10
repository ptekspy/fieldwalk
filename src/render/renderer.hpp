#pragma once
#include "frame.hpp"

namespace field {
struct RenderStats {
    int tiles = 0;
    int triangles = 0;
    int blades = 0;
};
class Renderer {
public:
    Renderer(int width, int height) : frame_(width, height) {}
    RenderStats render(const Field& field, Pose pose);
    const Frame& frame() const { return frame_; }
    static constexpr float grassRadius = 10;
private:
    Frame frame_;
    void drawNode(const SpatialMesh& mesh, int index, const Camera& camera, RenderStats& stats);
    void drawFace(const Face& face, const Camera& camera, RenderStats& stats);
};
}
