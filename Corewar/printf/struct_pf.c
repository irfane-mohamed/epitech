/*
** EPITECH PROJECT, 2025
** struct_pf
** File description:
** liste struct for pf
*/
#include <stdio.h>
#include <stddef.h>
#include <stdarg.h>
#include "my.h"
#include <unistd.h>

const flag_t ff[] = {
    {'c', my_putchar_len},
    {'C', my_putchar_len},
    {'s', my_putstrlen},
    {'d', call_my_put_nbrlen},
    {'i', call_my_put_nbrlen},
    {'%', my_putchar_per},
    {'n', modulo_n},
    {'o', call_my_put_nbr_o},
    {'x', call_my_put_nbr_x},
    {'X', call_my_put_nbr_xmaj},
    {'u', call_my_put_nbr_u},
    {'e', call_my_put_nbr_e},
    {'E', call_my_put_nbr_emaj},
    {'f', call_my_put_float},
    {'F', call_my_put_float},
    {'\0', NULL}
};

int verifchar(va_list list, char f, int count)
{
    int i = 0;
    int me = 0;

    while (ff[i].c != '\0'){
        if (f == ff[i].c){
            count = ff[i].ptr(list, count);
            i += 1;
            me = 1;
            break;
        }
        i += 1;
    }
    if (me == 0){
        write(1, "%", 1);
        my_putchar(f);
        count += 2;
    }
    return count;
}

int my_printf(const char *format, ...)
{
    int i = 0;
    int count = 0;
    va_list list;

    va_start(list, format);
    while (format[i] != 0){
        if (format[i] == '%'){
            count = verifchar(list, format[i + 1], count);
            i = i + 1;
        } else {
            my_putchar(format[i]);
            count += 1;
        }
        i += 1;
    }
    va_end(list);
    return count;
}
