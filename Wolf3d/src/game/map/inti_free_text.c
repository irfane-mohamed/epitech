/*
** EPITECH PROJECT, 2026
** Wolf3D
** File description:
** Shotgun display and state machine
*/
#include "my.h"

int init_textures(game_t *game)
{
    game->textures.wall =
        sfTexture_createFromFile("assets/wolftex/pics/wood.png", NULL);
    game->textures.floor =
        sfTexture_createFromFile("assets/wolftex/pics/greystone.png", NULL);
    if (game->textures.wall)
        sfTexture_setRepeated(game->textures.wall, sfTrue);
    if (game->textures.floor)
        sfTexture_setRepeated(game->textures.floor, sfTrue);
    return 0;
}

void free_textures(game_t *game)
{
    if (game->textures.wall)
        sfTexture_destroy(game->textures.wall);
    if (game->textures.floor)
        sfTexture_destroy(game->textures.floor);
    game->textures.wall = NULL;
    game->textures.floor = NULL;
}
