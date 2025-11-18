/*
** EPITECH PROJECT, 2025
** destroy_all.c
** File description:
** Destroy all files and finish the programm properly
*/

#include "include/my.h"
#include <stdlib.h>

void destroy_sprite(sprite_t **sprite)
{
    sfSprite_destroy((*sprite)->sprite);
    sfTexture_destroy((*sprite)->texture);
    free(*sprite);
    *sprite = NULL;
}

void finish_programm(sfRenderWindow *window, player_t **player,
    sprite_t **cursor)
{
    sfRenderWindow_destroy(window);
    destroy_sprite(cursor);
    my_putstr("YOU LOST, THE HUMANITY IS DOOMED BECAUSE OF YOU !!!\n");
    if ((*player)->act_kills > 0){
        my_putstr("But, at least, you killed ");
        my_put_nbr((*player)->act_kills);
        my_putstr(" demons.\n");
    } else {
        my_putstr("You didn't achieve to kill any demon...\n");
    }
    free(*player);
}
