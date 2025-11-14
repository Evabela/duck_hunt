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
#include <fcntl.h>
#include <unistd.h>

void general_behaviour(sfRenderWindow *window, sfEvent *event, sfSprite **sprite)
{
    if (sfRenderWindow_pollEvent(window, event)){
        analyse_events(window, *event, sprite);
    }
    sfRenderWindow_display(window);
}

int play_game(int width, int height)
{
    sfRenderWindow *window;
    sfVideoMode video_mode = {width, height, 32};
    sfClock *clock;
    sfEvent event;
    player_t *player = malloc(sizeof(player_t));

    clock = sfClock_create();
    (*player) = new_game_init_player();
    player->max_kills = 0;
    window = sfRenderWindow_create(video_mode,
        "The Celestial hunter", sfDefaultStyle, 0);
    while (sfRenderWindow_isOpen(window)){
        sfRenderWindow_clear(window, sfBlack);
        print_sprite(window, clock, &player);
        if (player->act_kills > player->max_kills)
            player->max_kills = player->act_kills;
        general_behaviour(window, &event, NULL);
    }
    sfRenderWindow_destroy(window);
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
