#pragma once

#include "game.hpp"
#include "renderer.hpp"
#include "input.hpp"

#include <SDL.h>
#include <memory>

namespace nd {

class App {
public:
    App();
    ~App();
    int run();

private:
    bool init();
    void shutdown();
    InputState pollInput();

    SDL_Window* window_ = nullptr;
    SDL_Renderer* sdlRenderer_ = nullptr;
    std::unique_ptr<Renderer> renderer_;
    Game game_;
    bool running_ = false;
    bool initialized_ = false;
};

} // namespace nd
