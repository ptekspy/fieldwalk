#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p build
# Allow a preconfigured SDK to supply its own compiler and SDL link flags.
sdl_cflags=${SDL_CFLAGS-$(pkg-config --cflags sdl2)}
sdl_libs=${SDL_LIBS-$(pkg-config --libs sdl2)}
"${CXX:-c++}" -std=c++17 -O2 -Wall -Wextra -Wpedantic $sdl_cflags \
    src/main.cpp src/game/*.cpp src/platform/*.cpp src/render/*.cpp src/world/*.cpp \
    $sdl_libs -o build/fieldwalk
