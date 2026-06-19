/*
** EPITECH PROJECT, 2025
** call my put nbr len
** File description:
** pk la fonction est rec
*/

#include <stdarg.h>
#include "my.h"

int call_my_put_nbrlen(va_list list, int count)
{
    int nb = va_arg(list, int);

    return (my_put_nbrlen(nb, &count));
}
