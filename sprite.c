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
    (*sprite_d)->costume = (*sprite_d)->costume->next;
}

void move_sprite(sfSprite *sprite, int rand_x, int rand_y)
{
    sfVector2f offset = {rand_x, -rand_y};

    sfSprite_move(sprite, offset);
}

void print_sprite(sfRenderWindow *window, sfClock *clock, player_t **player)
{
    sfTime my_time;
    sfEvent event;
    float seconds;
    sprite_t *demon = malloc(sizeof(sprite_t));

    srand(time(NULL));
    (*demon) = initialize_demons(window);
    (*demon).texture = sfTexture_createFromFile((*demon).costume->file_name, NULL);
    (*demon).sprite = sfSprite_create();
    sfSprite_setTexture((*demon).sprite, (*demon).texture, sfTrue);
    sfSprite_setPosition((*demon).sprite, demon->pos);
    sfRenderWindow_drawSprite(window, (*demon).sprite, NULL);
    while (sfSprite_getPosition((*demon).sprite).y > 0){
        sfRenderWindow_clear(window, sfBlack);
        sfTexture_destroy((*demon).texture);
        (*demon).texture = sfTexture_createFromFile((*demon).costume->file_name, NULL);
        sfSprite_setTexture((*demon).sprite, (*demon).texture, sfTrue);
        sfRenderWindow_drawSprite(window, (*demon).sprite, NULL);
        my_time = sfClock_getElapsedTime(clock);
        seconds = my_time.microseconds / 1000000.0;
        if (seconds > 0.1){
            move_rect(&demon);
            move_sprite((*demon).sprite, rand() % 5 - rand() % 10, rand() % 10 + 5);
            sfClock_restart(clock);
        }
        general_behaviour(window, &event, &(*demon).sprite);
        if ((*demon).sprite == NULL){
            (*player)->act_kills += 1;
            break;
        }
    }
    destroy_sprite(&demon);
}
