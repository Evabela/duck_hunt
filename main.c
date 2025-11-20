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

void general_behaviour(sfRenderWindow *window, sprite_t **sprite, player_t *player, int nb_sprites)
{
    sfEvent event;

    if (sfRenderWindow_pollEvent(window, &event)){
        analyse_events(window, event, sprite, player, nb_sprites);
    }
}

int play_game(int width, int height)
{
    sfRenderWindow *window = initialize_window(width, height);
    player_t *player = new_game_init_player();;
    world_t *world = init_world(window);
    audio_t *audio = init_audio();

    srand(time(NULL));
    player->max_kills = 0;
    print_score(window, 0);
    sfMusic_play(audio->music);
    while (sfRenderWindow_isOpen(world->window)){
        sfRenderWindow_clear(world->window, sfBlack);
        sfRenderWindow_drawSprite(world->window, world->backround->sprite, NULL);
        print_sprite(world, player, audio);
        general_behaviour(world->window, NULL, player, 0);
        sfRenderWindow_display(window);
    }
    sfMusic_stop(audio->music);
    destroy_audio(audio);
    finish_programm(world, player);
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
