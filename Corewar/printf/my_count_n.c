/*
** EPITECH PROJECT, 2025
** my_count_n
** File description:
** %n
*/

#include <stdarg.h>

int modulo_n(va_list list, int count)
{
    int *p = va_arg(list, int*);

    *p = count;
    return count;
}
