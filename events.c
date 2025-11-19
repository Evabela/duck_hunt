/*
** EPITECH PROJECT, 2025
** events.c
** File description:
** Manage the events
*/

#include "include/my.h"

void manage_mouse_clicks(sfRenderWindow *window,
    sfMouseButtonEvent *event, sfSprite **sprites, int nb_sprites)
{
    sfVector2i mouse_pos = {event->x, event->y};
    int width = sfSprite_getTextureRect(sprites[0]).width;
    sfVector2f sp_pos = {0, 0};
    sfVector2f curs_pos = {0, 0};

    for (int i = 0; i < nb_sprites; i++){
        sp_pos = sfSprite_getPosition(sprites[i]);
        curs_pos = sfRenderWindow_mapPixelToCoords(window, mouse_pos, NULL);
        if (curs_pos.x >= sp_pos.x && curs_pos.x <= sp_pos.x + width &&
        curs_pos.y >= sp_pos.y && curs_pos.y <= sp_pos.y + width)
            sfSprite_setPosition(sprites[i], (sfVector2f) {-30, -30});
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

void analyse_events(sfRenderWindow *window, sfEvent event, sfSprite **sprite, int nb_sprites)
{
    if (event.type == sfEvtMouseButtonPressed && nb_sprites > 0)
        manage_mouse_clicks(window, &event.mouseButton, sprite, nb_sprites);
    if (event.type == sfEvtClosed)
        close_window(window);
    if (event.type == sfEvtResized)
        resize_window(window, event);
}
