/*
** EPITECH PROJECT, 2025
** initialize_all.c
** File description:
** All's in the name, we initialize
*/

#include "include/my.h"
#include <stdlib.h>

static frames_t *initialize_animation(char **list_frame, int nb_frame)
{
    frames_t *frames;
    frames_t *first;

    for (int i = 0; i < nb_frame; i++){
        frames = malloc(sizeof(frames_t));
        frames->file_name = list_frame[i];
        frames->next = frames;
    }
    frames->next = NULL;
    first = frames;
    while (frames->next != NULL){
        frames->next;
    }
    frames->next = first;
    return frames;
}

sprite_t initialize_demons(void)
{
    sprite_t demon;
    frames_t *frames_demon;
    char *list_frame[13] = {"Assets/dem1.png",
        "Assets/dem2.png", "Assets/dem2.png",
        "Assets/dem3.png", "Assets/dem3.png",
        "Assets/dem4.png", "Assets/dem4.png",
        "Assets/dem5.png", "Assets/dem5.png",
        "Assets/dem5.png", "Assets/dem4.png",
        "Assets/dem3.png", "Assets/dem2.png"};
    
    frames_demon = initialize_animation(list_frame, 13);
    demon.alive = 1;
    demon.costume = frames_demon;
    demon.rect.height = 80;
    demon.rect.width = 80;
    demon.rect.left = 0;
    demon.rect.top = 0;
    return demon;
}

void new_game_init_player(player_t *player)
{
    player->act_kills = 0;
    player->lifes = 5;
}
