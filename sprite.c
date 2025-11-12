/*
** EPITECH PROJECT, 2025
** sprite.c
** File description:
** Manage the sprites
*/

#include "include/my.h"

void move_rect(sfIntRect *rect, int offset, int max_value)
{

}

void print_sprite(sfRenderWindow *window, sfClock *clock)
{
    sfIntRect rect;
    sfTexture *texture;
    sfSprite *sprite;
    sfTime time;
    float seconds;

    rect.top = 0;
    rect.left = 0;
    rect.width = 110;
    rect.height = 110;
    texture = sfTexture_createFromFile("Assets/spritesheet.png", &rect);
    sprite = sfSprite_create();
    sfSprite_setTexture(sprite, texture, sfTrue);
    sfRenderWindow_drawSprite(window, sprite, NULL);
    sfSprite_destroy(sprite);
    sfTexture_destroy(texture);
}
