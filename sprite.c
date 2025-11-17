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

static void set_char(sprite_t **character)
{
    sfSprite_setTexture((*character)->sprite, (*character)->texture, sfTrue);
    sfSprite_setTextureRect((*character)->sprite, (*character)->rect);
}

static void move_and_anim_sprite(sfRenderWindow *window,
    sprite_t **character, sfClock *clock)
{
    float seconds = 0;
    sfTime my_time;

    my_time = sfClock_getElapsedTime(clock);
    seconds = my_time.microseconds / 1000000.0;
    if (seconds > 0.07){
        move_rect(character);
        move_sprite((*character)->sprite,
            rand() % 5 - rand() % 10, rand() % 10 + 5);
        sfClock_restart(clock);
    }
    if (sfSprite_getPosition((*character)->sprite).x < 0)
        sfSprite_setPosition((*character)->sprite,
            (sfVector2f) {0, sfSprite_getPosition((*character)->sprite).y});
    if (sfSprite_getPosition((*character)->sprite).x > 720)
        sfSprite_setPosition((*character)->sprite,
            (sfVector2f) {720, sfSprite_getPosition((*character)->sprite).y});
}

void print_sprite(sfRenderWindow *window, sfClock *clock,
    player_t **player, sprite_t **cursor)
{
    sfEvent event;
    sprite_t *demon = malloc(sizeof(sprite_t));

    demon = initialize_demons(window);
    sfSprite_setPosition(demon->sprite, demon->pos);
    while (sfSprite_getPosition(demon->sprite).y > 0){
        sfRenderWindow_clear(window, sfBlack);
        print_score(window, (*player)->act_kills);
        set_char(&demon);
        sfRenderWindow_drawSprite(window, demon->sprite, NULL);
        update_cursor(window, cursor, clock);
        move_and_anim_sprite(window, &demon, clock);
        general_behaviour(window, &demon->sprite);
        if (demon->sprite == NULL){
            (*player)->act_kills += 1;
            break;
        }
    }
    destroy_sprite(&demon);
}
