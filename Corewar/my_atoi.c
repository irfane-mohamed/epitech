/*
** EPITECH PROJECT, 2026
** my_atoi.c
** File description:
** my_atoi.c
*/

int my_atoi(char *str)
{
    int result = 0;
    int i = 0;

    while (str[i] >= '0' && str[i] <= '9') {
        result = result * 10 + (str[i] - '0');
        i += 1;
    }
    return (result);
}
