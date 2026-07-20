#include "headers/fruit.h"

void Fruit::start(SDL_Renderer* render) {
    rect.w = config->unit;
    rect.h = config->unit;

    sprite = IMG_LoadTexture(render, "assets/fruit.bmp"); 
}

void Fruit::update() {
    if (snake->is_head_colliding_with(position)) {
        snake->grow();
        recalc_position();
    }
}

void Fruit::draw(SDL_Renderer* render) {
    rect.x = config->unit * position.x;
    rect.y = config->unit * position.y;
    SDL_RenderCopy(render, sprite, NULL, &rect);
}

void Fruit::recalc_position() {
    std::vector<vec2> available_pos;
    for (int x = 0; x < config->cols; x++) {
        for (int y = 0; y < config->rows; y++) {

            bool in_snake_body = false;
            for (size_t i = 0; i < snake->body.size(); i++) {
                if (x == snake->body[i].x && y == snake->body[i].y) {
                    in_snake_body = true;
                    break;
                }
            }

            if (in_snake_body)
                continue;

            vec2 pos = { x: x, y: y };
            available_pos.push_back(pos);
        }
    }

    std::uniform_int_distribution<int> dist(0, available_pos.size() - 1);
    int random_index = dist(m_gen);
    position.x = available_pos[random_index].x;
    position.y = available_pos[random_index].y;
}

void Fruit::end() {
    SDL_DestroyTexture(sprite);
}