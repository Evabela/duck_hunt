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

    for (int i = 0; i < nb_sprites; i++){
        tab[i] = initialize_demons();
        sfSprite_setPosition(tab[i]->sprite, tab[i]->pos);
    }
    return tab;
}

static void verif_lifes(world_t *world)
{
    sfTexture *pixels = sfTexture_createFromFile("Assets/heart.png", NULL);
    sfSprite *heart = sfSprite_create();

    sfSprite_setTexture(heart, pixels, sfTrue);
    sfSprite_setPosition(heart, (sfVector2f) {0, 600 - 20 - 15 * 2});
    sfSprite_setScale(heart, (sfVector2f) {2, 2});
    for (int i = 0; i < world->player->lifes; i++){
        sfSprite_move(heart, (sfVector2f) {i + 40, 0});
        sfRenderWindow_drawSprite(world->window, heart, NULL);
    }
    sfSprite_destroy(heart);
    sfTexture_destroy(pixels);
}

static void verif_sprite(world_t *world, sprite_t *sprite)
{
    if (sfSprite_getPosition(sprite->sprite).y < 0){
        world->player->lifes -= 1;
        sfSound_play(world->audio->lose_life);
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

static void update_demons(world_t *world, sprite_t **demon_tab, int nb_sprites)
{
    for (int i = 0; i < nb_sprites; i++){
        sfSprite_setTexture(demon_tab[i]->sprite, demon_tab[i]->texture,
            sfTrue);
        sfSprite_setTextureRect(demon_tab[i]->sprite, demon_tab[i]->rect);
        sfRenderWindow_drawSprite(world->window,
            demon_tab[i]->sprite, NULL);
        update_cursor(world);
        move_and_anim_sprite(world, demon_tab[i]);
        verif_sprite(world, demon_tab[i]);
    }
}

static void print_foreground(world_t *world)
{
    sfRenderWindow_drawSprite(world->window, world->top->sprite, NULL);
    sfRenderWindow_drawSprite(world->window, world->bottom->sprite, NULL);
    print_score(world);
    verif_lifes(world);
}

void print_sprite(world_t *world)
{
    sfEvent event;
    int nb_sprites = 2;
    sprite_t **demon_tab = create_tab_sprites(nb_sprites);

    while (world->player->lifes > 0 && sfRenderWindow_isOpen(world->window)){
        sfRenderWindow_clear(world->window, sfBlack);
        sfRenderWindow_drawSprite(world->window,
            world->backround->sprite, NULL);
        update_demons(world, demon_tab, nb_sprites);
        general_behaviour(world, demon_tab, nb_sprites);
        print_foreground(world);
        sfRenderWindow_display(world->window);
        if (world->player->lifes <= 0){
            close_window(world->window);
        }
    }
    destroy_tab_demons(demon_tab, nb_sprites);
}
