/*
** EPITECH PROJECT, 2025
** call my_put_nbr_E
** File description:
** comme l'autre mais avec e MAJ
*/

#include "my.h"
#include <stdarg.h>

int call_my_put_nbr_emaj(va_list list, int count)
{
    double nbr = va_arg(list, double);

    return my_put_nbr_emaj(nbr, count);
}
