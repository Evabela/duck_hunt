/*
** EPITECH PROJECT, 2025
** main
** File description:
** Main programm
*/

#include "include/my.h"
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

void update_cursor(world_t *world)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(world->window);
    sfVector2f pos_cursor = sfRenderWindow_mapPixelToCoords(world->window,
        mouse_pos, NULL);
    sfTime my_time;
    float seconds = 0;

    sfSprite_setTexture(world->cursor->sprite, world->cursor->texture, sfTrue);
    sfSprite_setTextureRect(world->cursor->sprite, world->cursor->rect);
    sfSprite_setPosition(world->cursor->sprite, pos_cursor);
    sfRenderWindow_drawSprite(world->window, world->cursor->sprite, NULL);
    my_time = sfClock_getElapsedTime(world->clock);
    seconds = my_time.microseconds / 1000000.0;
    if (seconds > 0.07){
        move_rect(&(world->cursor));
    }
}

void general_behaviour(sfRenderWindow *window, sfSprite **sprite)
{
    sfEvent event;

    if (sfRenderWindow_pollEvent(window, &event)){
        analyse_events(window, event, sprite);
    }
}

static void pass_to_sprite(void *my_wrld)
{
    world_t *world = (world_t *) my_wrld;
    print_sprite(world);
}

int play_game(int width, int height)
{
    sfRenderWindow *window = initialize_window(width, height);
    world_t *world = init_world(window);
    sfThread *create_demon = sfThread_create(pass_to_sprite, world);
    float seconds = 0;
    sfTime my_time;
    sfClock *general_clock = sfClock_create();

    srand(time(NULL));
    world->player->max_kills = 0;
    print_score(window, 0);
    while (sfRenderWindow_isOpen(window)){
        sfRenderWindow_clear(window, sfBlack);
        sfRenderWindow_drawSprite(window, world->backround->sprite, NULL);
        my_time = sfClock_getElapsedTime(general_clock);
        seconds = my_time.microseconds / 1000000.0;
        if (seconds > 2)
            sfThread_launch(create_demon);
        general_behaviour(window, NULL);
        sfRenderWindow_display(window);
    }
    finish_programm(world);
    sfThread_destroy(create_demon);
    return 0;
}

void explain_game(void)
{
    int fd;
    char buff[30000];

    fd = open("./explain_game.txt", O_RDONLY);
    read(fd, buff, 29999);
    my_putstr(buff);
    close(fd);
}

int main(int argc, char **argv)
{
    if (argc > 2)
        return 84;
    if (argc == 2 && argv[1][0] == '-' && argv[1][1] == 'h'
        && my_strlen(argv[1]) == 2){
        explain_game();
        play_game(800, 600);
        return 0;
    }
    if (argc == 1){
        play_game(800, 600);
        return 0;
    }
    return 84;
}
