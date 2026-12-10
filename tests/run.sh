#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build
"${CXX:-c++}" -std=c++17 -O2 -Wall -Wextra -Wpedantic tests/core.cpp \
  src/game/*.cpp src/world/*.cpp src/render/*.cpp -o build/core-tests
./build/core-tests
