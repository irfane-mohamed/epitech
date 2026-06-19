/*
** EPITECH PROJECT, 2025
** my_putchar_len
** File description:
** my_putchar_len
*/
#include <stdarg.h>
#include <unistd.h>

int my_putchar_len(va_list list, int count)
{
    char c = va_arg(list, int);

    write(1, &c, 1);
    return count + 1;
}
