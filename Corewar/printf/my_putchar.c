/*
** EPITECH PROJECT, 2025
** putchar len
** File description:
** my putchar printf
*/

#include <unistd.h>
#include <stdarg.h>

int my_putchar(char c)
{
    write(1, &c, 1);
    return 1;
}
