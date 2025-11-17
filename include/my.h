/*
** EPITECH PROJECT, 2025
** my
** File description:
** Header file
*/

#include <SFML/Graphics.h>
#include <SFML/Window/Event.h>

#ifndef MY_
    #define MY_

typedef struct sprite_s {
    sfSprite *sprite;
    sfVector2f pos;
    sfIntRect rect;
    int pos_max;
    sfTexture *texture;
} sprite_t;

typedef struct player_s {
    int lifes;
    int max_kills;
    int act_kills;
} player_t;

int my_put_nbr(int nb);
void my_puterror(char *str);
void my_putstr(char *str);
void my_putchar(char c);
int my_strlen(char const *str);
int my_intlen(int nb);
char *my_strcat(char *dest, char const *src);
char *my_revstr(char *str);

void analyse_events(sfRenderWindow *window, sfEvent event, sfSprite **sprite);
void close_window(sfRenderWindow *window);

void print_sprite(sfRenderWindow *window, sfClock *clock,
    player_t **player, sprite_t **cursor);
void move_rect(sprite_t **sprite_d);
void general_behaviour(sfRenderWindow *window, sfSprite **sprite);
void update_cursor(sfRenderWindow *window, sprite_t **cursor, sfClock *clock);
void print_score(sfRenderWindow *window, int score);

sfRenderWindow *initialize_window(int width, int height);
sprite_t *initialize_demons(sfRenderWindow *window);
sprite_t *initialize_cursor(void);
player_t *new_game_init_player(void);

void destroy_sprite(sprite_t **sprite);
void finish_programm(sfRenderWindow *window, player_t **player,
    sprite_t **cursor);

#endif /* MY_ */
