/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int quit(void *window)
{
    sfRenderWindow_close((sfRenderWindow *)window);
    return 0;
}
