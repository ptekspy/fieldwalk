# Fieldwalk

A small playable first-person field with a CPU triangle renderer. The world covers 288 × 288 metres. A winding dirt track, a few groves and some stones give you landmarks. Each grass blade is a single flat triangle, sparsely scattered across the field and drawn within a 10-metre horizontal radius of the player.

![The starting view rendered by Fieldwalk](docs/field.png)

## Play

On Linux x86-64 with the SDL2 runtime, extract the release ZIP and run:

```sh
./play.sh
```

The ZIP includes the tested executable in `build/fieldwalk`. The source checkout can also launch through `play.sh` once built. The default CPU image is 480 × 270, scaled to a resizable window. Change the internal resolution with `./play.sh --size 640x360`.

| Control | Action |
| --- | --- |
| W / S | Walk forwards / backwards |
| A / D | Strafe left / right |
| Left / right arrow | Turn |
| Up / down arrow | Look up / down |
| Left click, then move mouse | Capture pointer and look around |
| Escape | Release pointer, or quit if already released |
| Q or close window | Quit |

The controller moves at a fixed speed of 3.2 m/s and keeps the eye 1.65 m above the terrain. Steps start and stop immediately. Trees and rocks have simple circular blockers. The field ends at the outer hills.

## Build from source

Use a C++17 compiler, SDL2 development headers, pkg-config and a POSIX shell. On a prepared Linux desktop the build and tests run offline. On this project's original desktop a user-local compiler and headers are also available; run `. "$HOME/.local/share/fieldwalk/toolchain/env.sh"` before rebuilding there.

```sh
./build.sh
./tests/run.sh
./play.sh
```

`build.sh` accepts `CXX`, `SDL_CFLAGS` and `SDL_LIBS` for custom toolchains. Only the build needs development headers. The executable uses SDL2 window surfaces for CPU presentation.

## Capture and measure

```sh
./play.sh --headless --capture spawn.ppm
./play.sh --headless --demo --frames 240 --size 480x270 --capture walk.ppm
./play.sh --seed 42
```

Headless mode runs the same engine without opening a window. The demo follows a repeatable route with two simulation ticks per frame. PPM captures are lossless RGB. The final report includes the eye position, facing angles, submitted triangles, nearby grass blades, and CPU frame times over up to the last 240 frames. Timing excludes display transfer and the interactive frame-rate limiter. The window title shows the observed presentation rate. Interactive mode targets 60 frames per second.

## Where to start changing the engine

| Source | Responsibility |
| --- | --- |
| `src/world/terrain.cpp` | Seeded height grid, ground colours, walking surface and trail |
| `src/world/scenery.cpp` | Blade shape and spacing, tree and stone meshes |
| `src/world/spatial_mesh.cpp` | Spatial hierarchy for visibility checks on static scenery |
| `src/game/walker.cpp` | Movement, mouse look, eye height and walking speed |
| `src/render/renderer.cpp` | Tile culling, grass distance cutoff and draw submission |
| `src/render/clip.cpp`, `frame.cpp` | Frustum clipping, rasterisation and depth testing |
| `src/platform/window.cpp` | SDL input, CPU surface conversion and scaling |

Terrain, scenery, colours and sky are generated in code. The starter uses flat lighting and a hard cutoff for individual blades. The included screenshot is output from the engine. The project is MIT licensed.
