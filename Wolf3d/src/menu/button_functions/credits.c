/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

void credits_loop(sfRenderWindow *window, sfSprite *sprite)
{
    while (sfSprite_getPosition(sprite).y < 1080){
        sfRenderWindow_clear(window, sfBlack);
        sfSprite_move(sprite, (sfVector2f){0, 1});
        sfRenderWindow_drawSprite(window, sprite, NULL);
        sfRenderWindow_display(window);
    }
}

int credits(void *param)
{
    sfRenderWindow *window = (sfRenderWindow *)param;
    sfSprite *sprite = sfSprite_create();
    sfTexture *texture = NULL;

    if (!sprite)
        return 1;
    texture = sfTexture_createFromFile("assets/menu/credits.png", NULL);
    if (!texture){
        sfSprite_destroy(sprite);
        return 1;
    }
    sfSprite_setTexture(sprite, texture, sfTrue);
    sfSprite_setPosition(sprite, (sfVector2f){0, -1080});
    credits_loop(window, sprite);
    sfSprite_destroy(sprite);
    sfTexture_destroy(texture);
    return 0;
}
