/*
** EPITECH PROJECT, 2025
** my.h
** File description:
** lib my_printf
*/

#include <stdarg.h>

#ifndef MY_H
    #define MY_H

typedef struct flag {
    char c;
    int (*ptr)(va_list list, int count);
}flag_t;

int my_putchar(char c);
int my_putstr(char *str);
int my_putchar_len(va_list list, int count);
int my_putstrlen(va_list list, int count);
int my_put_nbrlen(long int nb, int *count);
int my_putchar_per(va_list list, int count);
int my_put_nbr_u(unsigned int nbr, int *count);
int my_put_nbr_o(unsigned int nbr, int *count);
int my_put_nbr_x(unsigned int nbr, int *count);
int my_put_nbr_xmaj(unsigned int nbr, int *count);
int my_put_float(double f, int count);
int my_put_nbr_e(double nbr, int count);
int my_put_nbr_emaj(double nbr, int count);
int modulo_n(va_list list, int count);
int call_my_put_nbr_o(va_list list, int count);
int call_my_put_nbr_u(va_list list, int count);
int call_my_put_nbr_x(va_list list, int count);
int call_my_put_nbr_xmaj(va_list list, int count);
int call_my_put_float(va_list list, int count);
int call_my_put_nbr_e(va_list list, int count);
int call_my_put_nbr_emaj(va_list list, int count);
int call_my_put_nbrlen(va_list list, int count);
int my_printf(const char *format, ...);

#endif // MY_H
