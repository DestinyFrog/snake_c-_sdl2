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
    cols: 12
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
    const int width = config.cols * config.unit;
    const int height = config.rows * config.unit;
    Game game = Game(width, height, 180, "snake", start, update, input, draw);

    if (game.init() == 1) return 1;
    game.loop();
    stop();
    game.end();

    return 0;
}