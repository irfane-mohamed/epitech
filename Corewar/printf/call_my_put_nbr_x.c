/*
** EPITECH PROJECT, 2025
** call my put nbr x
** File description:
** fonction intermediaire my_print-> my_put_nbr_x
*/
#include <stdarg.h>
#include "my.h"

int call_my_put_nbr_x(va_list list, int count)
{
    return (my_put_nbr_x(va_arg(list, unsigned int), &count));
}
