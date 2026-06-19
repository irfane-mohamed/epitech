/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** Player movement and collision handling
*/

#include "my.h"

void update_mouse_look(game_t *game)
{
    sfVector2u win_size = sfRenderWindow_getSize(game->window);
    sfVector2i center = {(int)win_size.x / 2, (int)win_size.y / 2};
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(game->window);
    int delta_x = mouse_pos.x - center.x;
    float sensitivity = 0.002f;

    if (delta_x != 0) {
        game->player.angle += delta_x * sensitivity;
        sfMouse_setPositionRenderWindow(center, game->window);
    }
}

void try_move_player(game_t *game, float new_x, float new_y)
{
    int tile_x = (int)(new_x / TILE_SIZE);
    int tile_y = (int)(new_y / TILE_SIZE);

    if (tile_x >= 0 && tile_x < game->map.width &&
        tile_y >= 0 && tile_y < game->map.height) {
        if (game->map.map[tile_y][tile_x] != '1') {
            game->player.x = new_x;
            game->player.y = new_y;
        }
    }
}

static void handle_movement(game_t *game)
{
    float angle = game->player.angle;
    float spd = SPEED_PLAYER;
    float nx = game->player.x;
    float ny = game->player.y;

    if (sfKeyboard_isKeyPressed(sfKeyZ))
        try_move_player(game, nx + cos(angle) * spd, ny + sin(angle) * spd);
    if (sfKeyboard_isKeyPressed(sfKeyS))
        try_move_player(game, nx - cos(angle) * spd, ny - sin(angle) * spd);
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        try_move_player(game, nx + cos(angle - M_PI / 2) * spd,
            ny + sin(angle - M_PI / 2) * spd);
    if (sfKeyboard_isKeyPressed(sfKeyD))
        try_move_player(game, nx + cos(angle + M_PI / 2) * spd,
            ny + sin(angle + M_PI / 2) * spd);
}

void update_player(game_t *game)
{
    if (sfRenderWindow_hasFocus(game->window))
        update_mouse_look(game);
    handle_movement(game);
}
