#ifndef SNAKE_H_
#define SNAKE_H_

#include <iostream>
#include <vector>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "util.h"

struct snake_part {
    int x;
    int y;
    float angle;
};

class Snake {
    private:
    const Config* config;
    vec2 direction;
    SDL_Rect rect;

    SDL_Texture* sprite;
    SDL_Rect sprite_head_rect;
    SDL_Rect sprite_tail_rect;
    SDL_Rect sprite_part_rect;
    SDL_Rect sprite_curve_rect;

    public:
    std::vector<snake_part> body;

    Snake(const Config* config): config(config) {}
    void start(SDL_Renderer*);
    void update();
    void draw(SDL_Renderer* render);
    void input(SDL_Event event);
    void grow();
    void die();
    bool is_head_colliding_with(vec2 target);
    void end();
};

#endif /* SNAKE_H_ */