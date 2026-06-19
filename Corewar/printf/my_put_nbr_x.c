/*
** EPITECH PROJECT, 2025
** my_put_nbr_x
** File description:
** %x
*/

#include "my.h"
#include <stdio.h>

int my_put_nbr_x(unsigned int nbr, int *count)
{
    const char hex [] ="0123456789abcdef";

    if (nbr >= 16) {
        *count = my_put_nbr_x(nbr / 16, count);
        *count = my_put_nbr_x(nbr % 16, count);
    } else {
        my_putchar(hex[nbr]);
    }
    return *count + 1;
}
