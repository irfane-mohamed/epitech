/*
** EPITECH PROJECT, 2025
** call my_put_float
** File description:
** printf
*/

#include "my.h"
#include <stdarg.h>

int call_my_put_float(va_list list, int count)
{
    double f = va_arg(list, double);

    return (my_put_float(f, count));
}
