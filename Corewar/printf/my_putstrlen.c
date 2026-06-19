/*
** EPITECH PROJECT, 2025
** put str len
** File description:
** strlen printf
*/
#include <stdarg.h>
#include "my.h"

int my_putstrlen(va_list list, int count)
{
    char *str = (char *) va_arg(list, char*);
    int i = 0;

    while (str[i] != '\0'){
        my_putchar(str[i]);
        i++;
    }
    return count + i;
}
