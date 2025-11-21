/*
** EPITECH PROJECT, 2025
** destroy_all.c
** File description:
** Destroy all files and finish the programm properly
*/

#include "include/my.h"
#include <stdlib.h>

void destroy_sprite(sprite_t *sprite)
{
    sfSprite_destroy(sprite->sprite);
    sfTexture_destroy(sprite->texture);
    if (sprite->clock != NULL)
        sfClock_destroy(sprite->clock);
    free(sprite);
}

static void destroy_tab_demons(sprite_t **tab, int nb_sprites)
{
    for (int i = 0; i < nb_sprites; i++){
        destroy_sprite(tab[i]);
    }
    free(tab);
}

void destroy_level(level_t *level)
{
    destroy_tab_demons(level->tab, level->nb_ennemies);
    free(level);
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
    destroy_sprite(world->cursor);
    destroy_sprite(world->backround);
    destroy_sprite(world->top);
    destroy_sprite(world->bottom);
    destroy_audio(world->audio);
    destroy_level(world->level);
    free(world);
}

void finish_programm(world_t *world)
{
    destroy_world(world);
    my_putstr("\nYOU LOST, HUMANITY IS DOOMED BECAUSE OF YOU !!!\n");
    if (world->player->act_kills > 0){
        my_putstr("But, at least, you killed ");
        my_put_nbr(world->player->act_kills);
        my_putstr(" demons.\n\n");
    } else {
        my_putstr("You didn't achieve to kill any demon...\n\n");
    }
    free(world->player);
}
