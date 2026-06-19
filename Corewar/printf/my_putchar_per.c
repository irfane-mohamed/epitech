/*
** EPITECH PROJECT, 2025
** my_putchar
** File description:
** my_putchar
*/

#include <unistd.h>
#include <stdarg.h>
#include "my.h"

int my_putchar_per(va_list list, int count)
{
    (void)list;
    write(1, "%", 1);
    return count + 1;
}
