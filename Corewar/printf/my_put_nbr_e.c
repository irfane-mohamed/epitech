/*
** EPITECH PROJECT, 2025
** my put nbr e
** File description:
** scientific notation in lowercase
*/

#include "my.h"

void put_p(int i)
{
    int count_replace = 0;

    my_putchar('e');
    if (i >= 0){
        my_putchar('+');
    } else {
        my_putchar('-');
        i = -i;
    }
    if (i < 10)
        my_putchar('0');
    my_put_nbrlen(i, &count_replace);
}

int my_put_nbr_e(double nbr, int count)
{
    int i = 0;

    while (nbr > 10){
        nbr = nbr / 10.0;
        i += 1;
    }
    while (nbr < 1 && nbr > 0.000000000000){
        nbr *= 10.0;
        i -= 1;
    }
    count = my_put_float(nbr, count);
    put_p(i);
    return count + 4;
}
