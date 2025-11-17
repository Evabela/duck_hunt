/*
** EPITECH PROJECT, 2025
** my_revstr
** File description:
** Reverse a string
*/

#include "../include/my.h"

void my_str_swap(char *a, char *b)
{
    char c;

    c = *a;
    *a = *b;
    *b = c;
}

char *my_revstr(char *str)
{
    char *start = str;
    char *end = str + my_strlen(str) - 1;

    while (start < end){
        my_str_swap(start, end);
        start++;
        --end;
    }
    return (str);
}
