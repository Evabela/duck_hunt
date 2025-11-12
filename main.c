/*
** EPITECH PROJECT, 2025
** main
** File description:
** Main programm
*/

#include "include/my.h"
#include <stdlib.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics.h>

int open_window(int width, int height)
{
    sfRenderWindow *window;
    sfVideoMode video_mode;
    sfEvent event;
    sfClock *clock;

    video_mode.width = width;
    video_mode.height = height;
    video_mode.bitsPerPixel = 32;
    clock = sfClock_create();
    window = sfRenderWindow_create(video_mode,
        "The Celestial hunter", sfDefaultStyle, 0);
    while (sfRenderWindow_isOpen(window)){
        if (sfRenderWindow_waitEvent(window, &event)){
            analyse_events(window, event);
        }
        print_sprite(window, clock);
        sfRenderWindow_display(window);
    }
    sfRenderWindow_destroy(window);
    return 0;
}

int main(void)
{
    open_window(800, 600);
    return 0;
}
