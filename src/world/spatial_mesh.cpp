#include "spatial_mesh.hpp"

namespace field {
static float coordinate(Vec3 p, int axis) {
    if (axis == 0) return p.x;
    if (axis == 1) return p.y;
    return p.z;
}
static Vec3 centroid(const Face& face) {
    return (face.a + face.b + face.c) * (1.f / 3);
}
SpatialMesh::SpatialMesh(Mesh mesh) : faces_(std::move(mesh).takeFaces()) {
    if (!faces_.empty()) partition(0, int(faces_.size()));
}
int SpatialMesh::partition(int first, int count) {
    Vec3 anchor = faces_[first].a;
    Box bounds{anchor, anchor};
    Vec3 center = centroid(faces_[first]);
    Box centers{center, center};
    for (int i = first; i < first + count; ++i) {
        const Face& face = faces_[i];
        bounds.include(face.a);
        bounds.include(face.b);
        bounds.include(face.c);
        centers.include(centroid(face));
    }
    int id = int(nodes_.size());
    nodes_.push_back({bounds, first, count});
    if (count <= 32) return id;
    Vec3 spread = centers.high - centers.low;
    int axis = spread.x >= spread.y ? 0 : 1;
    if (spread.z > coordinate(spread, axis)) axis = 2;
    if (coordinate(spread, axis) <= .001f) return id;
    auto begin = faces_.begin() + first;
    int leftCount = count / 2;
    std::nth_element(begin, begin + leftCount, begin + count, [axis](const Face& a, const Face& b) {
        return coordinate(centroid(a), axis) < coordinate(centroid(b), axis);
    });
    int left = partition(first, leftCount);
    int right = partition(first + leftCount, count - leftCount);
    nodes_[id].left = left;
    nodes_[id].right = right;
    return id;
}
}
