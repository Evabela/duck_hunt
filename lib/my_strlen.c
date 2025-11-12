/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Count the number of characters in a string
*/

int my_strlen(char const *str)
{
    int count = 0;

    while (*str != '\0'){
        count++;
        str++;
    }
    return (count);
}

int my_intlen(int nb)
{
    int res = 0;

    if (nb == 0)
        return 1;
    if (nb < 0)
        res++;
    while (nb != 0){
        res++;
        nb = nb / 10;
    }
    return res;
}
