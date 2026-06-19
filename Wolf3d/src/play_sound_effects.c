/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int shoot(game_t *game)
{
    sfSound_play(game->sounds[0]);
    return 0;
}

int reload(game_t *game)
{
    sfSound_play(game->sounds[1]);
    return 0;
}
