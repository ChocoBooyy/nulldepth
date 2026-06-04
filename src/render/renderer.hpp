#pragma once
#include <SDL.h>

namespace nd {
class Game;
class Renderer {
public:
    explicit Renderer(SDL_Renderer* sdl);
    void drawFrame(const Game& game);
private:
    SDL_Renderer* sdl_;
};
}
