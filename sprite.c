/*
** EPITECH PROJECT, 2025
** sprite.c
** File description:
** Manage the sprites
*/

#include "include/my.h"
#include <stdlib.h>
#include <time.h>

void move_rect(sfIntRect *rect, int offset, int max_value)
{
    rect->left += offset;
    if (rect->left >= max_value)
        rect->left = 0;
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

    srand(time(NULL));
    pos_sprite.x = rand() % (sfRenderWindow_getSize(window).x - rect->width);
    pos_sprite.y = sfRenderWindow_getSize(window).y * 2 / 3;
    texture = sfTexture_createFromFile("Assets/spritesheet.png", NULL);
    sprite = sfSprite_create();
    sfSprite_setTexture(sprite, texture, sfTrue);
    sfSprite_setPosition(sprite, pos_sprite);
    sfRenderWindow_drawSprite(window, sprite, NULL);
    while (sfSprite_getPosition(sprite).y > 0){
        sfRenderWindow_clear(window, sfBlack);
        sfSprite_setTexture(sprite, texture, sfTrue);
        sfSprite_setTextureRect(sprite, *rect);
        sfRenderWindow_drawSprite(window, sprite, NULL);
        my_time = sfClock_getElapsedTime(clock);
        seconds = my_time.microseconds / 1000000.0;
        if (seconds > 0.5){
            move_rect(rect, 110, 330);
            move_sprite(sprite, rand() % 40 - rand() % 50, rand() % 40 + 10);
            sfClock_restart(clock);
        }
        general_behaviour(window, &event, &sprite);
        if (sprite == NULL)
            break;
    }
    sfSprite_destroy(sprite);
    sfTexture_destroy(texture);
}
