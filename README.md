# Nulldepth

![Nulldepth gameplay](docs/images/screenshot.png)

A top-down shoot-em-up written in C++17 with SDL2. Every visual is drawn at
runtime from geometric primitives (filled polygons, circles, lines) using SDL2
and SDL2_gfx. There are no image, audio, or font assets: the ship, enemies,
bullets, explosions, and HUD glyphs are all generated in code.

You pilot a ship against descending waves of three enemy types. Each wave adds
more enemies and faster enemy fire. Clear a wave to advance; lose all three
lives and the run ends with your score and the persisted high score.

## Requirements

- A C++17 compiler (MSVC, Clang, or GCC)
- CMake 3.21 or newer
- SDL2
- SDL2_gfx

The easiest way to get the libraries on Windows is vcpkg. A `vcpkg.json`
manifest is included, so a configure step with the vcpkg toolchain pulls both
dependencies automatically:

```
cmake -B build -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake
```

On Linux or macOS, install SDL2 and SDL2_gfx through your package manager and
configure without the toolchain file.

## Build

```
cmake -B build
cmake --build build
```

The build copies the SDL2 and SDL2_gfx runtime libraries next to the executable,
so it runs directly from the build directory. A `scores.json` file is created in
the working directory the first time a high score is set.

## Controls

- Move: WASD or arrow keys (eight directions)
- Fire: Space (single shot on a cooldown)
- Restart after game over: Enter
- Quit: Escape or close the window

## Architecture

Source lives under `src/`, grouped by responsibility:

```
src/
  main.cpp            entry point, constructs and runs App
  core/
    config.hpp        all tunable constants (sizes, speeds, colors, waves)
    app.*             SDL setup and teardown, event polling, the main loop
    game.*            state machine and game logic, owns all entities
  entities/
    player.*          movement, firing cooldown, invincibility
    enemy.*           Enemy base plus Drone, Gunship, Bomber
    bullet.*          bullet value type and helpers
    explosion.*       expanding ring and scatter animation state
  render/
    renderer.*        every SDL draw call, no game logic
  io/
    score.*           ScoreManager, reads and writes scores.json
  util/
    math.hpp          Vec2 and small vector helpers
    input.hpp         InputState polled each frame
```

The design keeps a clear separation of concerns:

- Game logic never touches SDL drawing. `Game::update` is pure logic and could
  run without a window.
- The renderer never changes game state. It reads the `Game` through const
  accessors and draws.
- The only SDL usage outside the renderer is event polling in `app.cpp`.
- All constants live in `config.hpp` and are referenced by name.
- Bullets are stored in one flat vector owned by `Game`. Enemies are held as
  `unique_ptr` in a vector. There are no raw owning pointers.

The three enemy types share an `Enemy` base and differ in movement and fire
behavior: the Drone drifts on a sine wave while descending, the Gunship descends
straight and fires aimed shots, and the Bomber moves slowly on a diagonal and
fires a three-way spread.
