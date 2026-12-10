#include "session.hpp"

namespace field {
Session::Session(const Options& options)
    : field_(options.seed), walker_(field_), renderer_(options.width, options.height), demo_(options.demo) {}
Input Session::route() const {
    unsigned phase = ticks_ % 960;
    Input input;
    if (phase < 360) {
        input.forward = 1;
        input.turn = .08f;
    } else if (phase < 480) {
        input.turn = .55f;
    } else if (phase < 840) {
        input.forward = 1;
        input.turn = -.12f;
    } else {
        input.sideways = -.6f;
        input.turn = -.5f;
    }
    return input;
}
void Session::advance(Input input, double elapsed) {
    constexpr double tick = 1.0 / 120;
    remainder_ += std::clamp(elapsed, 0.0, .1);
    while (remainder_ >= tick) {
        walker_.walk(field_, demo_ ? route() : input, float(tick));
        remainder_ -= tick;
        ++ticks_;
    }
}
RenderStats Session::draw() {
    return renderer_.render(field_, walker_.camera());
}
}
