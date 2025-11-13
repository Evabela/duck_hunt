/*
** EPITECH PROJECT, 2025
** events.c
** File description:
** Manage the events
*/

#include "include/my.h"

sfSprite *manage_mouse_clicks(sfMouseButtonEvent *event, sfSprite *sprite)
{
    int x_sp = sfSprite_getPosition(sprite).x;
    int y_sp = sfSprite_getPosition(sprite).y;
    int x_m = event->x;
    int y_m = event->y;
    int width = sfSprite_getTextureRect(sprite).width;

    if (x_m >= x_sp && x_m <= x_sp + width &&
        y_m >= y_sp && y_m <= y_sp + width){
        return NULL;
    }
    return sprite;
}

void resize_window(sfRenderWindow *window, sfEvent event)
{
    sfFloatRect camera = {0, 0, event.size.width, event.size.height};
    sfView *view;

    view = sfView_createFromRect(camera);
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
        *sprite = manage_mouse_clicks(&event.mouseButton, *sprite);
    if (event.type == sfEvtClosed)
        close_window(window);
    if (event.type == sfEvtResized)
        resize_window(window, event);
}
