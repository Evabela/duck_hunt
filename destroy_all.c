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

void destroy_audio(audio_t *audio)
{
    sfMusic_destroy(audio->music);
    sfSound_destroy(audio->killing);
    sfSound_destroy(audio->lose_life);
    sfSoundBuffer_destroy(audio->buff_k);
    sfSoundBuffer_destroy(audio->buff_l);
    free(audio);
}

void destroy_world(world_t *world)
{
    sfRenderWindow_destroy(world->window);
    destroy_sprite(&(world->cursor));
    destroy_sprite(&(world->backround));
    destroy_sprite(&(world->top));
    destroy_sprite(&(world->bottom));
    sfClock_destroy(world->clock);
    free(world);
}

void finish_programm(world_t *world, player_t **player)
{
    destroy_world(world);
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
