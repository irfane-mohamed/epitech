/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int sound_toggle(void *menu)
{
    if (menu == NULL)
        return 1;
    if (((game_t *)(((void **)menu)[0]))->options.play_sound) {
        ((game_t *)(((void **)menu)[0]))->options.play_sound = 0;
    } else {
        ((game_t *)(((void **)menu)[0]))->options.play_sound = 1;
    }
    return 0;
}
