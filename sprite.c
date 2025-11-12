/*
** EPITECH PROJECT, 2025
** sprite.c
** File description:
** Manage the sprites
*/

#include "include/my.h"

void print_sprite(sfRenderWindow *window)
{
    sfIntRect rect;
    sfTexture *texture;
    sfSprite *sprite;

    rect.top = 0;
    rect.left = 0;
    rect.width = 110;
    rect.height = 110;
    texture = sfTexture_createFromFile("Assets/spritesheet.png", &rect);
    sprite = sfSprite_create();
    sfSprite_setTexture(sprite, texture, sfTrue);
    sfSprite_setTextureRect(sprite, rect);
    sfRenderWindow_drawSprite(window, sprite, NULL);
    sfSprite_destroy(sprite);
    sfTexture_destroy(texture);
}
