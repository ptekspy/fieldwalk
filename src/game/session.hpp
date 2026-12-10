#pragma once
#include "options.hpp"
#include "../render/renderer.hpp"

namespace field {
class Session {
public:
    explicit Session(const Options& options);
    void advance(Input input, double elapsed);
    void look(float x, float y) { walker_.look(x, y); }
    RenderStats draw();
    Pose pose() const { return walker_.camera(); }
    const Frame& frame() const { return renderer_.frame(); }
private:
    Field field_;
    Walker walker_;
    Renderer renderer_;
    bool demo_;
    double remainder_ = 0;
    unsigned ticks_ = 0;
    Input route() const;
};
}
