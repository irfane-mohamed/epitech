/*
** EPITECH PROJECT, 2025
** my putnbrlen
** File description:
** nbrlen printf
*/
#include <unistd.h>
#include "my.h"

int my_put_nbrlen(long int nb, int *count)
{
    if (nb < 0){
        write(1, "-", 1);
        nb = -nb;
        *count += 1;
    }
    if (nb >= 10){
        *count = my_put_nbrlen(nb / 10, count);
    }
    my_putchar(nb % 10 + '0');
    return *count + 1;
}
