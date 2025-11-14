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

void print_sprite(sfRenderWindow *window, sfIntRect *rect, sfClock *clock)
{
    sfTexture *texture;
    sfSprite *sprite;
    sfTime my_time;
    sfEvent event;
    float seconds;
    sfVector2f pos_sprite;
    sprite_t *demon = malloc(sizeof(sprite_t));

    srand(time(NULL));
    (*demon) = initialize_demons();
    pos_sprite.x = rand() % (sfRenderWindow_getSize(window).x - rect->width);
    pos_sprite.y = sfRenderWindow_getSize(window).y * 2 / 3;
    texture = sfTexture_createFromFile((*demon).costume->file_name, NULL);
    sprite = sfSprite_create();
    sfSprite_setTexture(sprite, texture, sfTrue);
    sfSprite_setPosition(sprite, pos_sprite);
    sfRenderWindow_drawSprite(window, sprite, NULL);
    while (sfSprite_getPosition(sprite).y > 0){
        sfRenderWindow_clear(window, sfBlack);
        sfTexture_destroy(texture);
        texture = sfTexture_createFromFile((*demon).costume->file_name, NULL);
        sfSprite_setTexture(sprite, texture, sfTrue);
        sfRenderWindow_drawSprite(window, sprite, NULL);
        my_time = sfClock_getElapsedTime(clock);
        seconds = my_time.microseconds / 1000000.0;
        if (seconds > 0.1){
            move_rect(&demon);
            move_sprite(sprite, rand() % 5 - rand() % 10, rand() % 10 + 5);
            sfClock_restart(clock);
        }
        general_behaviour(window, &event, &sprite);
        if (sprite == NULL)
            break;
    }
    sfSprite_destroy(sprite);
    destroy_sprite(&demon);
    sfTexture_destroy(texture);
}
