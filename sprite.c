/*
** EPITECH PROJECT, 2025
** sprite.c
** File description:
** Manage the sprites
*/

#include "include/my.h"
#include <stdlib.h>
#include <time.h>

void move_rect(sprite_t **sprite_d)
{
    (*sprite_d)->rect.left += (*sprite_d)->rect.width;
    if ((*sprite_d)->rect.left >= (*sprite_d)->pos_max)
        (*sprite_d)->rect.left = 0;
}

void move_sprite(sfSprite *sprite, int rand_x, int rand_y)
{
    sfVector2f offset = {rand_x, -rand_y};

    sfSprite_move(sprite, offset);
}

void print_sprite(sfRenderWindow *window, sfClock *clock, player_t **player, sprite_t **cursor)
{
    sfTime my_time;
    sfEvent event;
    float seconds = 0;
    sprite_t *demon = malloc(sizeof(sprite_t));

    demon = initialize_demons(window);
    sfSprite_setPosition(demon->sprite, demon->pos);
    while (sfSprite_getPosition(demon->sprite).y > 0){
        sfRenderWindow_clear(window, sfBlack);
        sfSprite_setTexture(demon->sprite, demon->texture, sfTrue);
        sfSprite_setTextureRect(demon->sprite, demon->rect);
        sfRenderWindow_drawSprite(window, demon->sprite, NULL);
        my_time = sfClock_getElapsedTime(clock);
        seconds = my_time.microseconds / 1000000.0;
        update_cursor(window, cursor, clock);
        if (seconds > 0.07){
            move_rect(&demon);
            move_sprite(demon->sprite, rand() % 5 - rand() % 10, rand() % 10 + 5);
            sfClock_restart(clock);
        }
        if (sfSprite_getPosition(demon->sprite).x < 0)
            sfSprite_setPosition(demon->sprite, (sfVector2f) {0, sfSprite_getPosition(demon->sprite).y});
        if (sfSprite_getPosition(demon->sprite).x > 720)
            sfSprite_setPosition(demon->sprite, (sfVector2f) {720, sfSprite_getPosition(demon->sprite).y});
        general_behaviour(window, &demon->sprite);
        if (demon->sprite == NULL){
            (*player)->act_kills += 1;
            break;
        }
    }
    destroy_sprite(&demon);
}
