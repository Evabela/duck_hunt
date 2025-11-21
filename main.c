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
#include <SFML/Audio.h>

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
    my_time = sfClock_getElapsedTime(world->cursor->clock);
    seconds = my_time.microseconds / 1000000.0;
    if (seconds > 0.07){
        move_rect(world->cursor);
        sfClock_restart(world->cursor->clock);
    }
}

void general_behaviour(world_t *world, sprite_t **sprite, int nb_sprites)
{
    sfEvent event;

    if (sfRenderWindow_pollEvent(world->window, &event)){
        analyse_events(world, event, sprite, nb_sprites);
    }
}

int play_game(int width, int height)
{
    sfRenderWindow *window = initialize_window(width, height);
    world_t *world = init_world(window);

    srand(time(NULL));
    world->player->max_kills = 0;
    print_score(world);
    sfMusic_play(world->audio->music);
    while (sfRenderWindow_isOpen(world->window)){
        sfRenderWindow_clear(world->window, sfBlack);
        sfRenderWindow_drawSprite(world->window,
            world->backround->sprite, NULL);
        print_sprite(world);
        if (world->player->act_kills > world->player->max_kills)
            world->player->max_kills = world->player->act_kills;
        menu_replay(world);
        sfRenderWindow_display(world->window);
    }
    sfMusic_stop(world->audio->music);
    finish_programm(world);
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
