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

int my_put_nbr(int nb);
void my_puterror(char *str);
void my_putstr(char *str);
void my_putchar(char c);
int my_strlen(char const *str);

void analyse_events(sfRenderWindow *window, sfEvent event, sfSprite *sprite);
sfSprite *print_sprite(sfRenderWindow *window, sfIntRect *rec, sfClock *clock);

#endif /* MY_ */
