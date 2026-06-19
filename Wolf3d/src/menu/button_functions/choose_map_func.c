/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int show_map(void *game)
{
    ((game_t *)game)->options.show_map =
        ((game_t *)game)->options.show_map == 0 ? 1 : 0;
    return 0;
}

int choose_map(void *map)
{
    ((game_t *)(((void **)map)[0]))->map_id = *((int *)(((void **)map)[1]));
    *((int *)(((void **)map)[2])) = 0;
    return 0;
}
