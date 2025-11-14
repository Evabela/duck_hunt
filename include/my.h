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

typedef struct window_s {
    int width;
    int height;
} window_t;

typedef struct frames_s {
    char *file_name;
    struct frames_s *next;
} frames_t;

typedef struct sprite_s {
    sfSprite *sprite;
    sfTexture *texture;
    sfVector2f pos;
    sfIntRect rect;
    frames_t *costume;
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

void analyse_events(sfRenderWindow *window, sfEvent event, sfSprite **sprite);
void print_sprite(sfRenderWindow *window, sfClock *clock);
void general_behaviour(sfRenderWindow *window,
    sfEvent *event, sfSprite **sprite);

sprite_t initialize_demons(sfRenderWindow *window);
void destroy_sprite(sprite_t **sprite);

#endif /* MY_ */
