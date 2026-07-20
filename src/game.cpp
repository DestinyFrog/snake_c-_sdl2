#include "headers/game.h"

int Game::init() {
    if (SDL_Init( SDL_INIT_EVERYTHING ) != 0) {
        std::cout
            << "error initializing SDL: "
            << SDL_GetError()
            << std::endl;
        return 1;
    }

    window = SDL_CreateWindow(title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_ALLOW_HIGHDPI);
    render = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);

    return 0;
}

int Game::loop() {
    if (start(render) == 1) return 1;

    while(running) {
        if (read_events() == 1) return 1;
        if (update() == 1) return 1;
        SDL_RenderClear( render );
        if (draw(render) == 1) return 1;
        SDL_SetRenderDrawColor( render, 0, 0, 0, 255 );
        SDL_RenderPresent( render );
        SDL_Delay(delay);
    }

    return 0;
}

void Game::end() {
    SDL_DestroyRenderer(render);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int Game::read_events() {
    while (SDL_PollEvent(&window_event)) {
        if (window_event.type == SDL_QUIT)
            running = false;

        if (input(window_event) == 1)
            return 1;
    }

    return 0;
}