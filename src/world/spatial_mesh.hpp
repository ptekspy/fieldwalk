#pragma once
#include "mesh.hpp"

namespace field {
struct MeshNode {
    Box bounds;
    int first = 0;
    int count = 0;
    int left = -1;
    int right = -1;
};
// The static scenery is partitioned once when the field is generated.
class SpatialMesh {
public:
    explicit SpatialMesh(Mesh mesh);
    const MeshNode& node(int i) const { return nodes_[i]; }
    const Face& face(int i) const { return faces_[i]; }
    bool empty() const { return faces_.empty(); }
private:
    int partition(int first, int count);
    std::vector<MeshNode> nodes_;
    std::vector<Face> faces_;
};
}
