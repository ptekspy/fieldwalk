#include "../src/game/session.hpp"
#include "../src/game/frame_times.hpp"
#include "../src/render/clip.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

using namespace field;
static bool close(float a, float b) { return std::abs(a - b) < .0001f; }

static void depthAndClipping() {
    Frame frame(24, 24);
    ScreenPoint a{2, 2, 1}, b{18, 2, 1}, c{2, 18, 1};
    frame.resetDepth();
    frame.draw(a, b, c, 17);
    a.inverseZ = b.inverseZ = c.inverseZ = .5f;
    frame.draw(c, b, a, 42);
    assert(frame.row(5)[5] == 17);
    frame.resetDepth();
    frame.draw(c, b, a, 42);
    assert(frame.row(5)[5] == 42);
    Camera camera({{0,0,0},0,0}, 160, 90);
    assert(clipTriangle({0,0,-1},{1,0,-1},{0,1,-1},camera).count == 0);
    Polygon visible = clipTriangle({-10,0,-1},{.5f,-.3f,1},{0,2,1},camera);
    assert(visible.count >= 3);
    for (int i=0; i<visible.count; ++i) {
        for (auto plane : camera.planes()) assert(plane.distance(visible.vertices[i]) > -.0001f);
    }
}
static void movement() {
    Field world(7341);
    Walker straight(world), diagonal(world);
    Vec3 start = straight.camera().eye;
    for (int i=0; i<120; ++i) {
        straight.walk(world, {1,0,0,0}, 1.f/120);
        diagonal.walk(world, {1,1,0,0}, 1.f/120);
    }
    Vec3 end = straight.camera().eye;
    Vec3 shift = diagonal.camera().eye - start;
    assert(close(end.z - start.z, 3.2f));
    assert(close(std::hypot(shift.x, shift.z), 3.2f));
    assert(close(end.y, world.terrain().height(end.x, end.z) + 1.65f));
    diagonal.look(0,100);
    assert(diagonal.camera().pitch < pi/2);
    auto boundary = world.constrain({10000,0,-10000}, .26f);
    assert(boundary.x < Terrain::halfSize && boundary.z > -Terrain::halfSize);
}
static void frameSampling() {
    FrameTimes times;
    for (int i=1; i<=300; ++i) times.record(i);
    auto result = times.summary();
    assert(result.mean == 180.5 && result.median == 180.5);
    assert(result.p95 == 288 && result.slowest == 300);
}
int main() {
    depthAndClipping();
    movement();
    frameSampling();
    std::cout << "Depth, clipping, movement and frame timing passed.\n";
}
