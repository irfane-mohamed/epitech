/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int options(void *param)
{
    game_t *game = (game_t *)(((void **)param)[0]);
    button_t **buttons = (button_t **)(((void **)param)[1]);
    int ret = 0;

    do {
        ret = options_menu(game, buttons);
    } while (ret == 2);
    return ret;
}
