/*
** EPITECH PROJECT, 2025
** initialize_all.c
** File description:
** All's in the name, we initialize
*/

#include "include/my.h"
#include <stdlib.h>
#include <time.h>

static void initialize_animation(char **list_frame,
    int nb_frame, frames_t **frames)
{
    frames_t *element;
    frames_t *first;

    element = malloc(sizeof(frames_t));
    element->file_name = list_frame[0];
    element->next = NULL;
    *frames = element;
    first = *frames;
    for (int i = 1; i < nb_frame; i++){
        element = malloc(sizeof(frames_t));
        element->file_name = list_frame[i];
        element->texture = sfTexture_createFromFile(element->file_name, NULL);
        element->next = NULL;
        (*frames)->next = element;
        *frames = element;
    }
    (*frames)->next = first;
    *frames = first;
}

sprite_t initialize_demons(sfRenderWindow *window)
{
    sprite_t demon;
    frames_t *frames_demon;
    char *list_frame[13] = {"Assets/dem1.png", "Assets/dem2.png",
        "Assets/dem2.png", "Assets/dem3.png", "Assets/dem3.png",
        "Assets/dem4.png", "Assets/dem4.png", "Assets/dem5.png",
        "Assets/dem5.png", "Assets/dem5.png", "Assets/dem4.png",
        "Assets/dem3.png", "Assets/dem2.png"};

    srand(time(NULL));
    initialize_animation(list_frame, 13, &frames_demon);
    demon.costume = frames_demon;
    demon.rect.height = 80;
    demon.rect.width = 80;
    demon.rect.left = 0;
    demon.rect.top = 0;
    demon.pos.x = rand() %
        (sfRenderWindow_getSize(window).x - demon.rect.width);
    demon.pos.y = sfRenderWindow_getSize(window).y * 2 / 3;
    return demon;
}

player_t new_game_init_player(void)
{
    player_t player;

    player.act_kills = 0;
    player.lifes = 5;
    return player;
}

static void destroy_anim(frames_t **animation)
{
    frames_t *head = *animation;
    frames_t *current = head->next;
    frames_t *next = NULL;

    while (current != head){
        next = current->next;
        sfTexture_destroy(current->texture);
        free(current);
        current = next;
    }
    free(head);
    *animation = NULL;
}

void destroy_sprite(sprite_t **sprite)
{
    destroy_anim(&((*sprite)->costume));
    sfSprite_destroy((*sprite)->sprite);
    free(*sprite);
    *sprite = NULL;
}
