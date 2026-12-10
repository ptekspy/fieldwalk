#include "frame_times.hpp"
#include <algorithm>
#include <cmath>
#include <numeric>

namespace field {
void FrameTimes::record(double milliseconds) {
    if (!std::isfinite(milliseconds) || milliseconds < 0) return;
    samples_[next_] = milliseconds;
    next_ = (next_ + 1) % samples_.size();
    count_ = std::min(count_ + 1, samples_.size());
}
Timing FrameTimes::summary() const {
    if (!count_) return {};
    auto sorted = samples_;
    auto end = sorted.begin() + count_;
    std::sort(sorted.begin(), end);
    double sum = std::accumulate(sorted.begin(), end, 0.0);
    double mean = sum / count_;
    double middle = sorted[count_ / 2];
    if (count_ % 2 == 0) middle = (middle + sorted[count_ / 2 - 1]) * .5;
    auto percentile = static_cast<std::size_t>(std::ceil(count_ * .95)) - 1;
    return {mean, middle, sorted[percentile], sorted[count_ - 1]};
}
}
