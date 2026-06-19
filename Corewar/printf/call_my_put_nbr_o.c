/*
** EPITECH PROJECT, 2025
** call my put nbr
** File description:
** all
*/
#include <stdarg.h>
#include "my.h"

int call_my_put_nbr_o(va_list list, int count)
{
    unsigned int nbr = va_arg(list, unsigned int);

    return my_put_nbr_o(nbr, &count);
}
