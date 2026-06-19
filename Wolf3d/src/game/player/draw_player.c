/*
** EPITECH PROJECT, 2026
** wold3d
** File description:
** wold3d
*/
#include "my.h"

int draw_player(sfRenderWindow *window, player_t *player)
{
    sfCircleShape *player_circle = sfCircleShape_create();

    if (!player_circle)
        return -1;
    sfCircleShape_setRadius(player_circle, TILE_SIZE / 4);
    sfCircleShape_setFillColor(player_circle, sfYellow);
    sfCircleShape_setPosition(player_circle,
        (sfVector2f){player->x - TILE_SIZE / 4, player->y - TILE_SIZE / 4});
    sfRenderWindow_drawCircleShape(window, player_circle, NULL);
    sfCircleShape_destroy(player_circle);
    return 0;
}
