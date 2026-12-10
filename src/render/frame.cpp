#include "frame.hpp"
#include <fstream>
#include <stdexcept>

namespace field {
Frame::Frame(int width, int height) : width_(width), height_(height) {
    if (width < 1 || height < 1 || width > 4096 || height > 4096) {
        throw std::invalid_argument("Invalid framebuffer dimensions");
    }
    pixels_.resize(width * height);
    depth_.resize(width * height);
}
void Frame::resetDepth() {
    std::fill(depth_.begin(), depth_.end(), 0.0f);
}
static float edge(ScreenPoint a, ScreenPoint b, float x, float y) {
    return (b.x - a.x) * (y - a.y) - (b.y - a.y) * (x - a.x);
}
void Frame::draw(ScreenPoint a, ScreenPoint b, ScreenPoint c, std::uint32_t colour) {
    float area = edge(a, b, c.x, c.y);
    if (std::abs(area) < .00001f) return;
    if (area < 0) {
        std::swap(b, c);
        area = -area;
    }
    int left = std::max(0, int(std::ceil(std::min({a.x, b.x, c.x}) - .5f)));
    int right = std::min(width_ - 1, int(std::floor(std::max({a.x, b.x, c.x}) - .5f)));
    int top = std::max(0, int(std::ceil(std::min({a.y, b.y, c.y}) - .5f)));
    int bottom = std::min(height_ - 1, int(std::floor(std::max({a.y, b.y, c.y}) - .5f)));
    if (left > right || top > bottom) return;
    float startX = left + .5f;
    float startY = top + .5f;
    float e0 = edge(b, c, startX, startY);
    float e1 = edge(c, a, startX, startY);
    float e2 = edge(a, b, startX, startY);
    float dx0 = b.y - c.y;
    float dx1 = c.y - a.y;
    float dx2 = a.y - b.y;
    float dy0 = c.x - b.x;
    float dy1 = a.x - c.x;
    float dy2 = b.x - a.x;
    float startDepth = (e0 * a.inverseZ + e1 * b.inverseZ + e2 * c.inverseZ) / area;
    float stepX = (dx0 * a.inverseZ + dx1 * b.inverseZ + dx2 * c.inverseZ) / area;
    float stepY = (dy0 * a.inverseZ + dy1 * b.inverseZ + dy2 * c.inverseZ) / area;
    for (int y = top; y <= bottom; ++y) {
        float w0 = e0, w1 = e1, w2 = e2;
        float depth = startDepth;
        int index = y * width_ + left;
        for (int x = left; x <= right; ++x, ++index) {
            if (w0 >= 0 && w1 >= 0 && w2 >= 0 && depth > depth_[index]) {
                pixels_[index] = colour;
                depth_[index] = depth;
            }
            w0 += dx0;
            w1 += dx1;
            w2 += dx2;
            depth += stepX;
        }
        e0 += dy0;
        e1 += dy1;
        e2 += dy2;
        startDepth += stepY;
    }
}
void Frame::savePPM(const std::string& path) const {
    std::ofstream out(path, std::ios::binary);
    out.exceptions(std::ios::failbit | std::ios::badbit);
    out << "P6\n" << width_ << " " << height_ << "\n255\n";
    for (std::uint32_t value : pixels_) {
        char rgb[] = {char(value >> 16), char(value >> 8), char(value)};
        out.write(rgb, 3);
    }
}
}
