/*
** EPITECH PROJECT, 2025
** comme nbr e
** File description:
** my_put_nbr_E
*/

#include "my.h"

void put_pp(int i)
{
    int count_replace = 0;

    my_putchar('E');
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

int my_put_nbr_emaj(double nbr, int count)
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
    put_pp(i);
    return count + 4;
}
