#ifndef FRUIT_H_
#define FRUIT_H_

#include <random>
#include <vector>
#include <SDL2/SDL_image.h>

#include "util.h"
#include "snake.h"

class Fruit {
    private:
    Config* config;
    vec2 position;
    Snake* snake;
    SDL_Rect rect;
    std::mt19937& m_gen;
    SDL_Texture* sprite;

    void recalc_position();

    public:
    Fruit(Config* config, Snake* snake, std::mt19937& gen):
        config(config),
        snake(snake),
        m_gen(gen)
    {}

    void start(SDL_Renderer*);
    void update();
    void draw(SDL_Renderer* render);
    void end();
};

#endif /* FRUIT_H_ */