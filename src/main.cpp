#include <iostream>
#include <random>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "headers/game.h"
#include "headers/snake.h"
#include "headers/fruit.h"

std::random_device rd;
std::mt19937 gen(rd());

Config config = Config {
    unit: 24,
    rows: 12,
    cols: 12,
    width: 24 * 12,
    height: 24 * 12
};

Snake snake = Snake(&config);
Fruit fruit = Fruit(&config, &snake, gen);

int start(SDL_Renderer* render) {
    snake.start(render);
    fruit.start(render);
    return 0;
}

int update() {
    snake.update();
    fruit.update();
    return 0;
}

int draw(SDL_Renderer* render) {
    SDL_SetRenderDrawColor(render, 69, 151, 73, 1);
    SDL_RenderClear(render);

    SDL_SetRenderDrawColor(render, 66, 99, 67, 1);
    for (int x = 0; x < config.cols; x++)
        SDL_RenderDrawLine(render, config.unit * x, 0, config.unit * x, config.height);

    for (int y = 0; y < config.rows; y++)
        SDL_RenderDrawLine(render, 0, config.unit * y, config.width, config.unit * y);

    snake.draw(render);
    fruit.draw(render);
    return 0;
}

int input(SDL_Event event) {
    snake.input(event);
    return 0;
}

void stop() {
    snake.end();
    fruit.end();
}

int main() {
    Game game = Game(config.width, config.height, 180, "snake", start, update, input, draw);

    if (game.init() == 1) return 1;
    game.loop();
    stop();
    game.end();

    return 0;
}