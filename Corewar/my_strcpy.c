/*
** EPITECH PROJECT, 2025
** my_strcpy
** File description:
** task01
*/

#include <unistd.h>


char *my_strcpy(char *dest, char const *src)
{
    int a = 0;

    while (src[a] != '\0'){
        dest[a] = src[a];
        a = a + 1;
    }
    dest[a] = '\0';
    return dest;
}
