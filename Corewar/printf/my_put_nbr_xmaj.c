/*
** EPITECH PROJECT, 2025
** my put nbr X
** File description:
** pareil que x mais en MAJ
*/
#include "my.h"
#include <stdio.h>

int my_put_nbr_xmaj(unsigned int nbr, int *count)
{
    const char hex[] = {"0123456789ABCDEF"};

    if (nbr >= 16){
        *count = my_put_nbr_xmaj(nbr / 16, count);
        *count = my_put_nbr_xmaj(nbr % 16, count);
    } else {
        my_putchar(hex[nbr]);
    }
    return *count + 1;
}
