#pragma once
#include "camera.hpp"
#include <string>

namespace field {
class Frame {
public:
    Frame(int width, int height);
    int width() const { return width_; }
    int height() const { return height_; }
    const std::uint32_t* data() const { return pixels_.data(); }
    std::uint32_t* row(int y) { return pixels_.data() + y * width_; }
    void resetDepth();
    void draw(ScreenPoint a, ScreenPoint b, ScreenPoint c, std::uint32_t colour);
    void savePPM(const std::string& path) const;
private:
    int width_, height_;
    std::vector<std::uint32_t> pixels_;
    std::vector<float> depth_;
};
}
