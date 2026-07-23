#include "headers/snake.h"

void Snake::start(SDL_Renderer* render) {
    direction.x = 0;
    direction.y = 0;

    int mid_x = (int) config->cols/2;
    int mid_y = (int) config->rows/2;
    body = {
        snake_part { x: mid_x, y: mid_y, angle: .0 },
        snake_part { x: mid_x, y: mid_y + 1, angle: .0 },
        snake_part { x: mid_x, y: mid_y + 2, angle: .0 },
    };

    sprite = IMG_LoadTexture(render, "assets/snake.bmp");

    sprite_head_rect.x = 0;
    sprite_head_rect.y = 0;
    sprite_head_rect.w = config->unit;
    sprite_head_rect.h = config->unit;

    sprite_tail_rect.x = config->unit * 3;
    sprite_tail_rect.y = 0;
    sprite_tail_rect.w = config->unit;
    sprite_tail_rect.h = config->unit;

    sprite_part_rect.x = config->unit;
    sprite_part_rect.y = 0;
    sprite_part_rect.w = config->unit;
    sprite_part_rect.h = config->unit;

    sprite_curve_rect.x = config->unit * 2;
    sprite_curve_rect.y = 0;
    sprite_curve_rect.w = config->unit;
    sprite_curve_rect.h = config->unit;
}

void Snake::update() {
    if (direction.x != 0 || direction.y != 0)
        for (size_t i = body.size() - 1; i > 0; i--) {
            body[i].x = body[i - 1].x; 
            body[i].y = body[i - 1].y;
            body[i].angle = body[i - 1].angle;
        }

    body[0].x += direction.x;
    body[0].y += direction.y;

    if (body[0].x < 0) body[0].x = config->cols - 1;
    if (body[0].y < 0) body[0].y = config->rows - 1;
    if (body[0].x >= config->cols) body[0].x = 0;
    if (body[0].y >= config->rows) body[0].y = 0;

    for (size_t i = 1; i < body.size(); i++)
        if (body[0].x == body[i].x && body[0].y == body[i].y)
            die();
}

void Snake::draw(SDL_Renderer* render) {
    rect.w = config->unit;
    rect.h = config->unit;
    for (size_t i = 0; i < body.size(); i++) {
        rect.x = body[i].x * config->unit;
        rect.y = body[i].y * config->unit;

        if (i == 0)
            SDL_RenderCopyEx(render, sprite, &sprite_head_rect, &rect, body[i].angle, NULL, SDL_FLIP_NONE);
        else if (i == body.size() - 1)
            SDL_RenderCopyEx(render, sprite, &sprite_tail_rect, &rect, body[i].angle, NULL, SDL_FLIP_NONE);
        else if (body[i].angle == body[i + 1].angle)
            SDL_RenderCopyEx(render, sprite, &sprite_part_rect, &rect, body[i].angle, NULL, SDL_FLIP_NONE);
        else
            SDL_RenderCopyEx(render, sprite, &sprite_curve_rect, &rect, body[i].angle, NULL,
                ((int) body[i].angle + 90) % 360 == body[i + 1].angle ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
    }
}

void Snake::input(SDL_Event event) {
    switch (event.key.keysym.sym) {
        case SDLK_UP:
        case SDLK_w:
            direction.x = 0;
            direction.y = -1;
            body[0].angle = 0;
        break;

        case SDLK_DOWN:
        case SDLK_s:
            direction.x = 0;
            direction.y = 1;
            body[0].angle = 180;
        break;

        case SDLK_LEFT:
        case SDLK_a:
            direction.x = -1;
            direction.y = 0;
            body[0].angle = 270;
        break;

        case SDLK_RIGHT:
        case SDLK_d:
            direction.x = 1;
            direction.y = 0;
            body[0].angle = 90;
        break;
    }
}

bool Snake::is_head_colliding_with(vec2 target) {
    return (body[0].x == target.x && body[0].y == target.y);
}

void Snake::grow() {
    snake_part last_part = body[body.size() - 1];
    snake_part tail = snake_part {
        x: -1,
        y: -1,
        angle: last_part.angle
    };
    body.push_back(tail);
}

void Snake::die() {
    direction.x = 0;
    direction.y = 0;

    body.erase(body.begin() + 3, body.end());
}

void Snake::end() {
    SDL_DestroyTexture(sprite);
}