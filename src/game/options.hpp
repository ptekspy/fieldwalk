#pragma once
#include <cstdint>
#include <string>

namespace field {
struct Options {
    int width = 480;
    int height = 270;
    std::uint32_t seed = 7341;
    int frames = 0;
    bool headless = false;
    bool demo = false;
    bool help = false;
    std::string output;
};
Options parseOptions(int argc, char** argv);
const char* usage();
}
