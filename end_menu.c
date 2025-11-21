/*
** EPITECH PROJECT, 2025
** end_menu.c
** File description:
** It's the pause / end menu
*/

#include "include/my.h"

void menu_replay(world_t *world)
{
    sprite_t *blurred_back = backround_init("Assets/back_blured.png");
    sfVector2f pos = {50, 20};

    while (sfRenderWindow_isOpen(world->window)){
        sfRenderWindow_clear(world->window, sfBlack);
        sfRenderWindow_drawSprite(world->window, blurred_back->sprite, NULL);
        print_text(world, "YOU LOST", 150, &pos);
        update_cursor(world);
        general_behaviour(world, NULL, 0);
        sfRenderWindow_display(world->window);
    }
}
