/*
** EPITECH PROJECT, 2025
** end_menu.c
** File description:
** It's the pause / end menu
*/

#include "include/my.h"
#include <stdlib.h>
#include <string.h>

char *return_score(int score, char *start)
{
    char *str = malloc(sizeof(char) *
        (my_strlen(start) + my_intlen(score)));
    sfVector2f pos = {400, 600 - 50 - 25};

    memset(str, 0, my_strlen(start) + my_intlen(score));
    str = my_strcat(str, start);
    str = my_strcat(str, int_to_str(score));
    return str;
}

void menu_replay(world_t *world)
{
    sprite_t *blurred_back = backround_init("Assets/back_blured.png");
    sfVector2f pos = {50, 20};
    sfVector2f pos_max_score = {200, 300};
    sfVector2f pos_score = {200, 400};
    char *max_score = return_score(world->player->max_kills, "MAX SCORE : ");
    char *curr_score = return_score(world->player->act_kills,
        "CURRENT SCORE : ");

    while (sfRenderWindow_isOpen(world->window)){
        sfRenderWindow_clear(world->window, sfBlack);
        sfRenderWindow_drawSprite(world->window, blurred_back->sprite, NULL);
        print_text(world, "YOU LOST", 150, &pos);
        print_text(world, max_score, 50, &pos_max_score);
        print_text(world, curr_score, 50, &pos_score);
        update_cursor(world);
        general_behaviour(world, NULL, 0);
        sfRenderWindow_display(world->window);
    }
    free(max_score);
    free(curr_score);
}
