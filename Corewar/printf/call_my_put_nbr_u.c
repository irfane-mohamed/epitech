/*
** EPITECH PROJECT, 2025
** call my put nbr U
** File description:
** call
*/
#include "my.h"
#include <stdarg.h>

int call_my_put_nbr_u(va_list list, int count)
{
    unsigned int nbr = va_arg(list, unsigned int);

    return my_put_nbr_u(nbr, &count);
}
