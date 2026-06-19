/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int toggle_fullscreen(sfRenderWindow **window, int *fullscreen)
{
    sfVideoMode mode = sfVideoMode_getDesktopMode();
    sfUint32 style = {0};
    sfRenderWindow *new_win = NULL;

    *fullscreen = !(*fullscreen);
    style = *fullscreen ? sfFullscreen : sfClose | sfResize;
    sfRenderWindow_destroy(*window);
    *window = NULL;
    new_win = sfRenderWindow_create(mode, "wolf3d", style, NULL);
    if (!new_win)
        return 1;
    *window = new_win;
    return 0;
}
