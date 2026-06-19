/*
** EPITECH PROJECT, 2025
** call my_put_nbr_e
** File description:
** call
*/

#include "my.h"
#include <stdarg.h>

int call_my_put_nbr_e(va_list list, int count)
{
    double nbr = va_arg(list, double);

    return my_put_nbr_e(nbr, count);
}
