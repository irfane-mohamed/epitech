/*
** EPITECH PROJECT, 2025
** call my put nbr X
** File description:
** link into nbr_X and printf
*/

#include <stdarg.h>
#include "my.h"

int call_my_put_nbr_xmaj(va_list list, int count)
{
    unsigned int nbr = va_arg(list, int);

    return (my_put_nbr_xmaj(nbr, &count));
}
