/*
** EPITECH PROJECT, 2025
** my_put_float basic
** File description:
** BASIC
*/
#include "my.h"

int my_putstr(char *str)
{
    int i = 0;

    while (str[i] != 0){
        my_putchar(str[i]);
        i += 1;
    }
    return i;
}
