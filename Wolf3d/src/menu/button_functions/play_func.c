/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int play(void *menu)
{
    *((int *)menu) = 0;
    write(1, "Lets play\n", 10);
    return 0;
}
