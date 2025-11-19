/*
** EPITECH PROJECT, 2025
** sprite.c
** File description:
** Manage the sprites
*/

#include "include/my.h"
#include <stdlib.h>
#include <time.h>

sprite_t **create_tab_sprites(int nb_sprites)
{
    sprite_t **tab = malloc(sizeof(sprite_t *));

    for (int i = 0; i < nb_sprites; i++)
    {
        tab[i] = malloc(sizeof(sprite_t));
        tab[i] = initialize_demons();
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

static int verif_sprites(sprite_t **sprite, int nb_sp)
{
    for (int i = 0; i < nb_sp; i++){
        if (sfSprite_getPosition(sprite[i]).y > 0)
            return 1;
    }
    return 0;
}

void print_sprite(world_t *world, player_t **player, int nb_sprites)
{
    sfEvent event;
    sprite_t **demon = create_tab_sprites(nb_sprites);
    float seconds = 0;

    for (int i = 0; i < nb_sprites; i++)
        sfSprite_setPosition(demon[i]->sprite, demon[i]->pos);
    while (verif_sprites(demon, nb_sprites) == 1){
        sfRenderWindow_clear(world->window, sfBlack);
        sfRenderWindow_drawSprite(world->window, world->backround->sprite, NULL);
        for (int i = 0; i < nb_sprites; i++){
            if (demon[i] != NULL){
                set_char(&demon[i]);
                sfRenderWindow_drawSprite(world->window, demon[i]->sprite, NULL);
                move_and_anim_sprite(world, &demon);
            }
            update_cursor(world);
        }
        sfRenderWindow_drawSprite(world->window, world->top->sprite, NULL);
        sfRenderWindow_drawSprite(world->window, world->bottom->sprite, NULL);
        verif_lifes(world->window, (*player)->lifes);
        print_score(world->window, (*player)->act_kills);
        general_behaviour(world->window, demon, nb_sprites);
    }
    if (demon[0]->sprite != NULL)
        (*player)->lifes -= 1;
    destroy_sprite(&demon);
    if ((*player)->lifes <= 0)
        close_window(world->window);
}
