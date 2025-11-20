/*
** EPITECH PROJECT, 2025
** events.c
** File description:
** Manage the events
*/

#include "include/my.h"
#include <stdlib.h>

void manage_mouse_clicks(world_t *world,
    sfMouseButtonEvent *event, sprite_t **sprite, int nb_sprites)
{
    sfVector2i mouse_pos = {event->x, event->y};
    int width = sfSprite_getTextureRect(sprite[0]->sprite).width;
    sfVector2f sp_pos = {0, 0};
    sfVector2f curs_pos = {0, 0};

    for (int i = 0; i < nb_sprites; i++){
        sp_pos = sfSprite_getPosition(sprite[i]->sprite);
        curs_pos = sfRenderWindow_mapPixelToCoords(world->window,
            mouse_pos, NULL);
        if (curs_pos.x >= sp_pos.x && curs_pos.x <= sp_pos.x + width &&
            curs_pos.y >= sp_pos.y && curs_pos.y <= sp_pos.y + width){
            sfSound_play(world->audio->killing);
            sfSprite_setPosition(sprite[i]->sprite,
                (sfVector2f) {rand() % (800 - sprite[i]->rect.width),
                    600 * 2 / 3});
            world->player->act_kills += 1;
        }
    }
}

void resize_window(sfRenderWindow *window, sfEvent event)
{
    float normal_ratio = (float) 800 / (float) 600;
    float current_ratio = (float) sfRenderWindow_getSize(window).x /
        (float) sfRenderWindow_getSize(window).y;
    sfView *view = sfView_create();
    sfFloatRect viewport = {0, 0, 1, 1};

    sfView_reset(view, (sfFloatRect) {0, 0, 800, 600});
    sfView_setCenter(view, (sfVector2f) {400, 300});
    if (current_ratio > normal_ratio){
        viewport.width = normal_ratio / current_ratio;
        viewport.left = (1 - viewport.width) / 2;
    } else {
        viewport.height = current_ratio / normal_ratio;
        viewport.top = (1 - viewport.height) / 2;
    }
    sfView_setViewport(view, viewport);
    sfRenderWindow_setView(window, view);
    sfView_destroy(view);
}

void close_window(sfRenderWindow *window)
{
    sfRenderWindow_close(window);
}

void analyse_events(world_t *world, sfEvent event,
    sprite_t **sprite, int nb_sprites)
{
    if (event.type == sfEvtMouseButtonPressed && sprite != NULL)
        manage_mouse_clicks(world, &event.mouseButton, sprite, nb_sprites);
    if (event.type == sfEvtClosed)
        close_window(world->window);
    if (event.type == sfEvtResized)
        resize_window(world->window, event);
}
