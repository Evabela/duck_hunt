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


sprite_t **create_tab_sprites(int nb_sprites)
{
    sprite_t **tab = malloc(sizeof(sprite_t *) * nb_sprites);

    for (int i = 0; i < nb_sprites; i++)
    {
        tab[i] = initialize_demons();
        sfSprite_setPosition(tab[i]->sprite, tab[i]->pos);
    }
    return tab;
}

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
    sfSprite_destroy(heart);
    sfTexture_destroy(pixels);
}

static void verif_sprite(sprite_t *sprite, player_t *player)
{
    if (sfSprite_getPosition(sprite->sprite).y < 0){
        player->lifes -= 1;
        sfSprite_setPosition(sprite->sprite,
            (sfVector2f) {rand() % (800 - sprite->rect.width),
            600 * 2 / 3});
    }
}

void move_rect(sprite_t *sprite_d)
{
    sprite_d->rect.left += sprite_d->rect.width;
    if (sprite_d->rect.left >= sprite_d->pos_max)
        sprite_d->rect.left = 0;
}

void move_sprite(sfSprite *sprite, int rand_x, int rand_y)
{
    sfVector2f offset = {rand_x, -rand_y};

    sfSprite_move(sprite, offset);
}

static void set_char(sprite_t *character)
{
    sfSprite_setTexture(character->sprite, character->texture, sfTrue);
    sfSprite_setTextureRect(character->sprite, character->rect);
}

static void move_and_anim_sprite(world_t *world, sprite_t *character)
{
    float seconds = 0;
    sfTime my_time;

    my_time = sfClock_getElapsedTime(character->clock);
    seconds = my_time.microseconds / 1000000.0;
    if (seconds > 0.07){
        move_rect(character);
        move_sprite(character->sprite,
            rand() % 5 - rand() % 10, rand() % 10 + 5);
        sfClock_restart(character->clock);
    }
    if (sfSprite_getPosition(character->sprite).x < 0)
        sfSprite_setPosition(character->sprite,
            (sfVector2f) {0, sfSprite_getPosition(character->sprite).y});
    if (sfSprite_getPosition(character->sprite).x > 720)
        sfSprite_setPosition(character->sprite,
            (sfVector2f) {720, sfSprite_getPosition(character->sprite).y});
}

void print_sprite(world_t *world, player_t *player, audio_t *audio)
{
    sfEvent event;
    int nb_sprites = 2;
    sprite_t **demon_tab = create_tab_sprites(nb_sprites);

    for (int i = 0; i < nb_sprites; i++)
        set_char(demon_tab[i]);
    while (player->lifes > 0){
        sfRenderWindow_clear(world->window, sfBlack);
        sfRenderWindow_drawSprite(world->window,
            world->backround->sprite, NULL);
        for (int i = 0; i < nb_sprites; i++){
            set_char(demon_tab[i]);
            sfRenderWindow_drawSprite(world->window, demon_tab[i]->sprite, NULL);
            update_cursor(world);
            move_and_anim_sprite(world, demon_tab[i]);
            verif_sprite(demon_tab[i], player);
        }
        general_behaviour(world->window, demon_tab, player, nb_sprites);
        sfRenderWindow_drawSprite(world->window, world->top->sprite, NULL);
        sfRenderWindow_drawSprite(world->window, world->bottom->sprite, NULL);
        print_score(world->window, player->act_kills);
        verif_lifes(world->window, player->lifes);
        sfRenderWindow_display(world->window);
        if (player->lifes <= 0){
            close_window(world->window);
            break;
        }
    }
    /*
    if (demon->sprite != NULL){
        player->lifes -= 1;
        sfSound_play(audio->lose_life);
    } else {
        sfSound_play(audio->killing);
        player->act_kills += 1;
    }
        */
    for (int i = 0; i < nb_sprites; i++){
        destroy_sprite(demon_tab[i]);
    }
    free(demon_tab);
}
