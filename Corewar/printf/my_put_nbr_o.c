/*
** EPITECH PROJECT, 2025
** my_put_nbr_o
** File description:
** %o
*/
#include <unistd.h>
#include "my.h"
#include <stdarg.h>

int my_put_nbr_o(unsigned int nbr, int *count)
{
    if (nbr >= 8) {
        *count = my_put_nbr_o(nbr / 8, count);
    }
    my_putchar((nbr % 8) + 48);
    return *count + 1;
}
