/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int render_background(game_t *game, char *path)
{
    sfTexture *texture = NULL;
    sfSprite *sprite = NULL;

    texture = sfTexture_createFromFile(path, NULL);
    if (!texture)
        return 1;
    sprite = sfSprite_create();
    if (!sprite){
        sfTexture_destroy(texture);
        return 1;
    }
    sfSprite_setTexture(sprite, texture, sfFalse);
    sfRenderWindow_drawSprite(game->window, sprite, NULL);
    sfTexture_destroy(texture);
    sfSprite_destroy(sprite);
    return 0;
}
