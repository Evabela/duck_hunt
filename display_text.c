/*
** EPITECH PROJECT, 2025
** display_text.c
** File description:
** Display text on the Window
*/

#include "include/my.h"
#include <stdlib.h>
#include <string.h>

char * int_to_str(int nb)
{
    int len_nb = my_intlen(nb);
    char *str_nb = malloc(sizeof(char) * (len_nb + 1));
    int ten = 10;

    memset(str_nb, 0, len_nb + 1);
    for (int i = 0; i < len_nb; i++){
        str_nb[i] = nb % 10 + '0';
        nb = nb / 10;
    }
    str_nb = my_revstr(str_nb);
    return str_nb;
}

void print_score(world_t *world)
{
    int score = world->player->act_kills;
    sfFont *font = sfFont_createFromFile("Fonts/Pixellari.ttf");
    sfText *text = sfText_create();
    char *str = malloc(sizeof(char) * (9 + my_intlen(score)));

    memset(str, 0, 9 + my_intlen(score));
    str = my_strcat(str, "SCORE : ");
    str = my_strcat(str, int_to_str(score));
    sfText_setFont(text, font);
    sfText_setString(text, str);
    sfText_setCharacterSize(text, 50);
    sfText_setPosition(text, (sfVector2f) {400, 600 - 50 - 25});
    sfRenderWindow_drawText(world->window, text, NULL);
    sfText_destroy(text);
    sfFont_destroy(font);
    free(str);
}
