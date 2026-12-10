#include "options.hpp"
#include <charconv>
#include <stdexcept>
#include <string_view>

namespace field {
static unsigned number(std::string_view input, unsigned low, unsigned high) {
    unsigned n = 0;
    auto result = std::from_chars(input.data(), input.data() + input.size(), n);
    if (result.ec != std::errc{} || result.ptr != input.data() + input.size() || n < low || n > high) {
        throw std::invalid_argument("Invalid number: " + std::string(input));
    }
    return n;
}
Options parseOptions(int argc, char** argv) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        std::string_view arg = argv[i];
        auto value = [&]() -> std::string_view {
            if (++i >= argc) throw std::invalid_argument("Missing value for " + std::string(arg));
            return argv[i];
        };
        if (arg == "--headless") options.headless = true;
        else if (arg == "--demo") options.demo = true;
        else if (arg == "--help" || arg == "-h") options.help = true;
        else if (arg == "--frames") options.frames = number(value(), 1, 1000000);
        else if (arg == "--seed") options.seed = number(value(), 0, UINT32_MAX);
        else if (arg == "--capture") options.output = value();
        else if (arg == "--size") {
            auto size = value();
            auto split = size.find('x');
            if (split == size.npos) throw std::invalid_argument("Expected WIDTHxHEIGHT");
            options.width = number(size.substr(0, split), 80, 1920);
            options.height = number(size.substr(split + 1), 60, 1080);
        } else throw std::invalid_argument("Unknown option: " + std::string(arg));
    }
    if (options.headless && !options.frames) options.frames = 1;
    return options;
}
const char* usage() {
    return "Fieldwalk - CPU-rendered first-person field\n"
           "Walk: WASD. Look: arrow keys or click and move mouse. Esc releases mouse; Q quits.\n"
           "  --size WIDTHxHEIGHT  Internal render size (default 480x270)\n"
           "  --seed NUMBER        Generate a repeatable field\n"
           "  --frames N           Stop after N frames\n"
           "  --capture FILE.ppm   Save the final CPU image\n"
           "  --headless           Render without opening a window (default one frame)\n"
           "  --demo               Follow a repeatable walking route\n";
}
}
