/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** Rendering 3D
*/

#include "my.h"

void draw_3d_view(sfRenderWindow *window, game_t *game)
{
    draw_floor_ceiling(window, game);
    draw_textured_walls(window, game);
}
