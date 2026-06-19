/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** task03
*/

#include <unistd.h>

int my_strlen(char const *str)
{
    int a = 0;

    while (*str != '\0'){
        str = str + 1;
        a = a + 1;
    }
    return a;
}
