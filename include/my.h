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

void analyse_events(sfRenderWindow *window, sfEvent event);
void print_sprite(sfRenderWindow *window);

#endif /* MY_ */
