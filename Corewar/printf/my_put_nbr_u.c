/*
** EPITECH PROJECT, 2025
** my_putfloat
** File description:
** %uu
*/

#include <unistd.h>
#include "my.h"

int my_put_nbr_u(unsigned int nbr, int *count)
{
    if (nbr >= 10) {
        *count = my_put_nbr_u(nbr / 10, count);
    }
    my_putchar(nbr % 10 + '0');
    return *count + 1;
}
