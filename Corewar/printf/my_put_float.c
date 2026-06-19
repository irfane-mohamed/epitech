/*
** EPITECH PROJECT, 2025
** my_put_float
** File description:
** test put float // printf
*/
#include "my.h"
#include <stdio.h>
#include <stdarg.h>
#include <unistd.h>

int my_put_nbr(int nb)
{
    if (nb >= 10){
        my_put_nbr(nb / 10);
    }
    my_putchar(nb % 10 + '0');
    return 0;
}

int b_coma(double f)
{
    int bc = (int)f;

    if (f < 0){
        bc = -bc;
        my_putchar('-');
    }
    return bc;
}

int a_coma(double f)
{
    int reste = 0;
    int bc = 0;
    double ac = 0;
    int div = 100000;

    if (f < 0)
        f = -f;
    bc = (int)f;
    ac = (f - bc) * 10000000 + 0.00000000000000001;
    reste = (int) ac % 10;
    ac = ac / 10.0;
    if (reste >= 5){
        ac += 1;
    }
    while (ac / div == 0){
        my_putchar('0');
        div = div / 10;
    }
    return (int)ac;
}

double calc_nac(double f, int bc)
{
    if (f < 0){
        f = -f;
    }
    return f - bc * 1.0;
}

int my_put_float(double f, int count)
{
    int bc = b_coma(f);
    int ac = a_coma(f);
    double nac = calc_nac(f, bc);

    if (ac == 1000000){
        bc += 1;
        ac = 0;
    }
    count = my_put_nbrlen(bc, &count);
    count += my_putchar('.');
    if (ac == 0){
        count += my_putstr("000000");
        return count;
    }
    while (nac < 0.1){
        nac = nac * 10.0;
        my_putchar('0');
    }
    my_put_nbr(ac);
    return count + 6;
}
