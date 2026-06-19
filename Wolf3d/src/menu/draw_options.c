/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

void draw_sound_switch(game_t *game, sfRectangleShape *rect, int value)
{
    sfRectangleShape_setSize(rect, (sfVector2f){126, 40});
    sfRectangleShape_setPosition(rect, (sfVector2f){967, 393});
    sfRectangleShape_setFillColor(rect, sfBlack);
    sfRectangleShape_setOutlineColor(rect, sfWhite);
    sfRenderWindow_drawRectangleShape(game->window, rect, NULL);
    sfRectangleShape_setPosition(rect, (sfVector2f){game->options.play_sound
            ? 1057 : 972, 398});
    sfRectangleShape_setSize(rect, (sfVector2f){30, 30});
    sfRectangleShape_setFillColor(rect,
        game->options.play_sound ? sfGreen : sfRed);
    if (value)
        return;
    sfRenderWindow_drawRectangleShape(game->window, rect, NULL);
}

void draw_map_switch(game_t *game, sfRectangleShape *rect, int value)
{
    sfRectangleShape_setSize(rect, (sfVector2f){126, 40});
    sfRectangleShape_setPosition(rect, (sfVector2f){967, 481});
    sfRectangleShape_setFillColor(rect, sfBlack);
    sfRectangleShape_setOutlineColor(rect, sfWhite);
    sfRenderWindow_drawRectangleShape(game->window, rect, NULL);
    sfRectangleShape_setPosition(rect, (sfVector2f){game->options.show_map
            ? 1057 : 972, 486});
    sfRectangleShape_setSize(rect, (sfVector2f){30, 30});
    sfRectangleShape_setFillColor(rect,
        game->options.show_map ? sfGreen : sfRed);
    if (value)
        return;
    sfRenderWindow_drawRectangleShape(game->window, rect, NULL);
}

int draw_sliders_and_res(game_t *game, sfRectangleShape *rect)
{
    sfFont *font = sfFont_createFromFile("assets/fonts.ttf");
    sfText *text = NULL;

    if (!font)
        return 1;
    text = sfText_create();
    if (!text){
        sfFont_destroy(font);
        return 1;
    }
    sfText_setFont(text, font);
    sfText_setCharacterSize(text, 20);
    draw_birghtness_slider(game, rect);
    draw_sensitivity_slider(game, rect);
    draw_resolution_presets(game, text, rect);
    sfText_destroy(text);
    sfFont_destroy(font);
    return 0;
}
