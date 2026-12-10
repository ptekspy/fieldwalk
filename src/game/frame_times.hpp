#pragma once
#include <array>
#include <cstddef>

namespace field {
struct Timing {
    double mean;
    double median;
    double p95;
    double slowest;
};
// Rolling timings of simulation and CPU drawing, excluding window presentation and frame pacing.
class FrameTimes {
public:
    void record(double milliseconds);
    Timing summary() const;
private:
    std::array<double, 240> samples_{};
    std::size_t next_ = 0;
    std::size_t count_ = 0;
};
}
