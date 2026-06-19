/*
** EPITECH PROJECT, 2025
** my_putstrlen_n
** File description:
** %n
*/

#include "my.h"
#include <unistd.h>
#include <stdarg.h>
#include <stdio.h>

int my_putstrr(const char *str)
{
    int a = 0;

    while (str[a] != '\0'){
        my_putchar(str[a]);
        a = a + 1;
        return 0;
    }
    return 0;
}

int my_putstrlen_n(const char *format)
{
    int n = 0;

    while (*format != '\0') {
        n = n + 1;
        if (format[n] == '%' && format[n + 1] == 'n'){
            my_putstrr(format);
            return n;
        }
    }
    return 0;
}
