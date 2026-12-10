#include "game/session.hpp"
#include "game/frame_times.hpp"
#include "platform/window.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <thread>

namespace field {
using Clock = std::chrono::steady_clock;

static void report(const Session& session, const RenderStats& stats, int frames, Timing timing) {
    Pose pose = session.pose();
    std::cout << std::fixed << std::setprecision(3)
              << "frames=" << frames << " eye=(" << pose.eye.x << "," << pose.eye.y << "," << pose.eye.z
              << ") yaw=" << pose.yaw << " pitch=" << pose.pitch << " tiles=" << stats.tiles
              << " triangles=" << stats.triangles << " nearby_blades=" << stats.blades << "\n"
              << "CPU frame ms (last 240 max): mean=" << timing.mean << " median=" << timing.median
              << " p95=" << timing.p95 << " worst=" << timing.slowest << "\n";
}
static int offline(const Options& options) {
    Session session(options);
    RenderStats stats;
    FrameTimes times;
    for (int i = 0; i < options.frames; ++i) {
        auto start = Clock::now();
        session.advance({}, 1.0 / 60);
        stats = session.draw();
        times.record(std::chrono::duration<double, std::milli>(Clock::now() - start).count());
    }
    if (!options.output.empty()) session.frame().savePPM(options.output);
    report(session, stats, options.frames, times.summary());
    return 0;
}
static int interactive(const Options& options) {
    Video video;
    Session session(options);
    Window window(960, 540);
    auto previous = Clock::now();
    auto lastTitle = previous;
    int frames = 0;
    int sampled = 0;
    RenderStats stats;
    FrameTimes times;
    while (!options.frames || frames < options.frames) {
        auto start = Clock::now();
        Events events = window.poll();
        if (events.quit) break;
        session.look(events.lookX, events.lookY);
        session.advance(window.movement(), std::chrono::duration<double>(start - previous).count());
        previous = start;
        stats = session.draw();
        times.record(std::chrono::duration<double, std::milli>(Clock::now() - start).count());
        window.present(session.frame());
        ++frames;
        ++sampled;
        double sampleTime = std::chrono::duration<double>(start - lastTitle).count();
        if (sampleTime >= .7) {
            std::ostringstream title;
            title << "Fieldwalk | " << std::lround(sampled / sampleTime)
                  << " fps | WASD: walk | arrows: look | click: mouse | Q: quit";
            window.setTitle(title.str());
            lastTitle = start;
            sampled = 0;
        }
        std::this_thread::sleep_until(start + std::chrono::microseconds(16667));
    }
    if (!options.output.empty() && frames) session.frame().savePPM(options.output);
    report(session, stats, frames, times.summary());
    return 0;
}
}
int main(int argc, char** argv) {
    try {
        field::Options options = field::parseOptions(argc, argv);
        if (options.help) {
            std::cout << field::usage();
            return 0;
        }
        return options.headless ? field::offline(options) : field::interactive(options);
    } catch (const std::exception& error) {
        std::cerr << "Fieldwalk: " << error.what() << "\n";
        return 1;
    }
}
