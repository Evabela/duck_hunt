/*
** EPITECH PROJECT, 2025
** events.c
** File description:
** Manage the events
*/

#include "include/my.h"

sfSprite *manage_mouse_clicks(sfRenderWindow *window,
    sfMouseButtonEvent *event, sfSprite *sprite)
{
    int x_sp = sfSprite_getPosition(sprite).x;
    int y_sp = sfSprite_getPosition(sprite).y;
    sfVector2i mouse_pos = {event->x, event->y};
    int x_m = sfRenderWindow_mapPixelToCoords(window, mouse_pos, NULL).x;
    int y_m = sfRenderWindow_mapPixelToCoords(window, mouse_pos, NULL).y;
    int width = sfSprite_getTextureRect(sprite).width;

    if (x_m >= x_sp && x_m <= x_sp + width &&
        y_m >= y_sp && y_m <= y_sp + width){
        return NULL;
    }
    return sprite;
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

void analyse_events(sfRenderWindow *window, sfEvent event, sfSprite **sprite)
{
    if (event.type == sfEvtMouseButtonPressed && *sprite != NULL)
        *sprite = manage_mouse_clicks(window, &event.mouseButton, *sprite);
    if (event.type == sfEvtClosed)
        close_window(window);
    if (event.type == sfEvtResized)
        resize_window(window, event);
}
