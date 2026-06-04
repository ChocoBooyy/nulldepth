#include "app.hpp"
#include "config.hpp"

#include <SDL.h>
#include <algorithm>

namespace nd {

using cfg::WINDOW_TITLE;
using cfg::WINDOW_WIDTH;
using cfg::WINDOW_HEIGHT;

App::App() = default;

App::~App() {
    shutdown();
}

bool App::init() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    window_ = SDL_CreateWindow(
        WINDOW_TITLE,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        0
    );
    if (!window_) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        return false;
    }

    sdlRenderer_ = SDL_CreateRenderer(
        window_,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (!sdlRenderer_) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return false;
    }

    renderer_ = std::make_unique<Renderer>(sdlRenderer_);
    initialized_ = true;
    return true;
}

int App::run() {
    if (!init()) return 1;

    running_ = true;
    Uint64 prev = SDL_GetPerformanceCounter();
    Uint64 freq = SDL_GetPerformanceFrequency();

    while (running_) {
        Uint64 now = SDL_GetPerformanceCounter();
        double dt = static_cast<double>(now - prev) / static_cast<double>(freq);
        prev = now;
        dt = std::min(dt, 0.05);

        InputState input = pollInput();
        if (!running_) break;

        game_.update(input, dt);
        renderer_->drawFrame(game_);
    }

    shutdown();
    return 0;
}

InputState App::pollInput() {
    bool restartPressed = false;

    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            running_ = false;
        } else if (ev.type == SDL_KEYDOWN && !ev.key.repeat) {
            if (ev.key.keysym.sym == SDLK_ESCAPE) running_ = false;
            else if (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_KP_ENTER) restartPressed = true;
        }
    }

    const Uint8* keys = SDL_GetKeyboardState(nullptr);
    InputState in;
    in.moveUp    = keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP];
    in.moveDown  = keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN];
    in.moveLeft  = keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT];
    in.moveRight = keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT];
    in.fire      = keys[SDL_SCANCODE_SPACE];
    in.restart   = restartPressed;
    return in;
}

void App::shutdown() {
    renderer_.reset();
    if (sdlRenderer_) {
        SDL_DestroyRenderer(sdlRenderer_);
        sdlRenderer_ = nullptr;
    }
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
    if (initialized_) {
        SDL_Quit();
        initialized_ = false;
    }
}

} // namespace nd
