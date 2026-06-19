/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int logo_func(void *param)
{
    (void)param;
    sfSleep(sfSeconds(2));
    write(2, "Segmentation fault (core dumped)\n", 34);
    return 1;
}
