/*
** EPITECH PROJECT, 2025
** sprite.c
** File description:
** Manage the sprites
*/

#include "include/my.h"
#include <stdlib.h>
#include <time.h>
#include <SFML/Audio.h>

static void verif_lifes(sfRenderWindow *window, int nb_life)
{
    sfTexture *pixels = sfTexture_createFromFile("Assets/heart.png", NULL);
    sfSprite *heart = sfSprite_create();

    sfSprite_setTexture(heart, pixels, sfTrue);
    sfSprite_setPosition(heart, (sfVector2f) {0, 600 - 20 - 15 * 2});
    sfSprite_setScale(heart, (sfVector2f) {2, 2});
    for (int i = 0; i < nb_life; i++){
        sfSprite_move(heart, (sfVector2f) {i + 40, 0});
        sfRenderWindow_drawSprite(window, heart, NULL);
    }
}

void move_rect(sprite_t **sprite_d)
{
    (*sprite_d)->rect.left += (*sprite_d)->rect.width;
    if ((*sprite_d)->rect.left >= (*sprite_d)->pos_max)
        (*sprite_d)->rect.left = 0;
}

void move_sprite(sfSprite *sprite, int rand_x, int rand_y)
{
    sfVector2f offset = {rand_x, -rand_y};

    sfSprite_move(sprite, offset);
}

static void set_char(sprite_t **character)
{
    sfSprite_setTexture((*character)->sprite, (*character)->texture, sfTrue);
    sfSprite_setTextureRect((*character)->sprite, (*character)->rect);
}

static void move_and_anim_sprite(world_t *world, sprite_t **character)
{
    float seconds = 0;
    sfTime my_time;

    my_time = sfClock_getElapsedTime(world->clock);
    seconds = my_time.microseconds / 1000000.0;
    if (seconds > 0.07){
        move_rect(character);
        move_sprite((*character)->sprite,
            rand() % 5 - rand() % 10, rand() % 10 + 5);
        sfClock_restart(world->clock);
    }
    if (sfSprite_getPosition((*character)->sprite).x < 0)
        sfSprite_setPosition((*character)->sprite,
            (sfVector2f) {0, sfSprite_getPosition((*character)->sprite).y});
    if (sfSprite_getPosition((*character)->sprite).x > 720)
        sfSprite_setPosition((*character)->sprite,
            (sfVector2f) {720, sfSprite_getPosition((*character)->sprite).y});
}

void print_sprite(world_t *world, player_t **player)
{
    sfEvent event;
    sprite_t *demon = malloc(sizeof(sprite_t));
    float seconds = 0;
    sfSoundBuffer *buff_life = sfSoundBuffer_createFromFile("Music_and_sounds/lose_heart.mp3");
    sfSoundBuffer *buff_exp = sfSoundBuffer_createFromFile("Music_and_sounds/explosion1.mp3");
    sfSound *life = sfSound_create();
    sfSound *explosion = sfSound_create();

    demon = initialize_demons();
    sfSprite_setPosition(demon->sprite, demon->pos);
    sfSound_setBuffer(life, buff_life);
    sfSound_setVolume(explosion, 80);
    sfSound_setBuffer(explosion, buff_exp);
    while (sfSprite_getPosition(demon->sprite).y > 0){
        sfRenderWindow_clear(world->window, sfBlack);
        sfRenderWindow_drawSprite(world->window, world->backround->sprite, NULL);
        set_char(&demon);
        sfRenderWindow_drawSprite(world->window, demon->sprite, NULL);
        update_cursor(world);
        move_and_anim_sprite(world, &demon);
        sfRenderWindow_drawSprite(world->window, world->top->sprite, NULL);
        sfRenderWindow_drawSprite(world->window, world->bottom->sprite, NULL);
        verif_lifes(world->window, (*player)->lifes);
        print_score(world->window, (*player)->act_kills);
        general_behaviour(world->window, &demon->sprite);
        if (demon->sprite == NULL){
            sfSound_play(explosion);
            (*player)->act_kills += 1;
            break;
        }
    }
    if (demon->sprite != NULL){
        (*player)->lifes -= 1;
        sfSound_play(life);
    }
    destroy_sprite(&demon);
    if ((*player)->lifes <= 0)
        close_window(world->window);
}
