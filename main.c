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

void update_cursor(sfRenderWindow *window, sprite_t **cursor, sfClock *clock)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(window);
    sfVector2f pos_cursor = sfRenderWindow_mapPixelToCoords(window, mouse_pos, NULL);
    sfTime my_time;
    float seconds = 0;

    sfSprite_setTexture((*cursor)->sprite, (*cursor)->texture, sfTrue);
    sfSprite_setTextureRect((*cursor)->sprite, (*cursor)->rect);
    sfSprite_setPosition((*cursor)->sprite, pos_cursor);
    sfRenderWindow_drawSprite(window, (*cursor)->sprite, NULL);
    my_time = sfClock_getElapsedTime(clock);
    seconds = my_time.microseconds / 1000000.0;
    if (seconds > 0.07){
        move_rect(cursor);
    }
}

void general_behaviour(sfRenderWindow *window, sfSprite **sprite)
{
    sfEvent event;

    if (sfRenderWindow_pollEvent(window, &event)){
        analyse_events(window, event, sprite);
    }
    sfRenderWindow_display(window);
}

int play_game(int width, int height)
{
    sfRenderWindow *window;
    sfVideoMode video_mode = {width, height, 32};
    sfClock *clock;
    player_t *player = malloc(sizeof(player_t));
    sprite_t *cursor = malloc(sizeof(sprite_t));

    clock = sfClock_create();
    srand(time(NULL));
    player = new_game_init_player();
    player->max_kills = 0;
    cursor = initialize_cursor();
    window = sfRenderWindow_create(video_mode,
        "The Celestial hunter", sfDefaultStyle, 0);
    sfRenderWindow_setFramerateLimit(window, 120);
    sfRenderWindow_setMouseCursorVisible(window, sfFalse);
    while (sfRenderWindow_isOpen(window)){
        sfRenderWindow_clear(window, sfBlack);
        print_sprite(window, clock, &player, &cursor);
        if (player->act_kills > player->max_kills)
            player->max_kills = player->act_kills;
        general_behaviour(window, NULL);
    }
    sfRenderWindow_destroy(window);
    destroy_sprite(&cursor);
    my_putstr("Player score : ");
    my_put_nbr(player->act_kills);
    my_putchar('\n');
    free(player);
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
