#ifndef GAME_H_
#define GAME_H_

#include <iostream>
#include <functional>

#include <SDL2/SDL.h>

class Game {
    private:
    int width;
    int height;
    int delay;
    const char* title;
    bool running = true;

    SDL_Window* window;
    SDL_Event window_event;

    std::function<int(SDL_Renderer*)> start;
    std::function<int()> update;
    std::function<int(SDL_Event)> input;
    std::function<int(SDL_Renderer*)> draw;

    int read_events();

    public:
    SDL_Renderer* render;

    Game(
        int width,
        int height,
        int delay,
        const char* title,
        std::function<int(SDL_Renderer*)> start,
        std::function<int()> update,
        std::function<int(SDL_Event)> input,
        std::function<int(SDL_Renderer*)> draw
    ):
        width(width),
        height(height),
        delay(delay),
        title(title),
        start(start),
        update(update),
        input(input),
        draw(draw)
    {}

    int init();
    void end();
    int loop();
};

#endif /* GAME_H_ */