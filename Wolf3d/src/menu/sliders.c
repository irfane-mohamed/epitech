/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

void draw_birghtness_slider(game_t *game, sfRectangleShape *rect)
{
    sfRectangleShape_setSize(rect, (sfVector2f){20, 20});
    sfRectangleShape_setFillColor(rect, sfBlack);
    sfRectangleShape_setOutlineColor(rect, sfWhite);
    sfRectangleShape_setPosition(rect, (sfVector2f){965 +
            (game->options.brightness * 2.25), 575});
    sfRenderWindow_drawRectangleShape(game->window, rect, NULL);
}

void draw_sensitivity_slider(game_t *game, sfRectangleShape *rect)
{
    sfRectangleShape_setSize(rect, (sfVector2f){20, 20});
    sfRectangleShape_setFillColor(rect, sfBlack);
    sfRectangleShape_setOutlineColor(rect, sfWhite);
    sfRectangleShape_setPosition(rect, (sfVector2f){965 +
            (game->options.sensitivity * 2.25), 660});
    sfRenderWindow_drawRectangleShape(game->window, rect, NULL);
}

void draw_volume_slider(game_t *game, sfRectangleShape *rect)
{
    sfRectangleShape_setSize(rect, (sfVector2f){20, 20});
    sfRectangleShape_setFillColor(rect, sfBlack);
    sfRectangleShape_setOutlineColor(rect, sfWhite);
    sfRectangleShape_setPosition(rect, (sfVector2f){965 +
            (game->options.volume * 2.25), 740});
    sfRenderWindow_drawRectangleShape(game->window, rect, NULL);
}

static void change_sensitivity(game_t *game, sfVector2f *init_pos,
    button_t **buttons, sfRectangleShape *rect)
{
    sfEvent event = {0};
    sfVector2i Pos = {0};
    sfVector2f worldPos = {0};
    int level = game->options.sensitivity;

    while (1) {
        if (slide_events(game->window, &event))
            return;
        Pos = sfMouse_getPositionRenderWindow(game->window);
        worldPos = sfRenderWindow_mapPixelToCoords(game->window, Pos, NULL);
        game->options.sensitivity = level + (worldPos.x - init_pos->x) / 2.25f;
        if (game->options.sensitivity < 0)
            game->options.sensitivity = 0;
        if (game->options.sensitivity > 100)
            game->options.sensitivity = 100;
        sfRenderWindow_clear(game->window, sfBlack);
        options_menu_display(game, buttons, rect);
        sfRenderWindow_display(game->window);
    }
}

static void change_brightness(game_t *game, sfVector2f *init_pos,
    button_t **buttons, sfRectangleShape *rect)
{
    sfEvent event = {0};
    sfVector2i Pos = {0};
    sfVector2f worldPos = {0};
    int level = game->options.brightness;

    while (1) {
        if (slide_events(game->window, &event))
            return;
        Pos = sfMouse_getPositionRenderWindow(game->window);
        worldPos = sfRenderWindow_mapPixelToCoords(game->window, Pos, NULL);
        game->options.brightness = level + (worldPos.x - init_pos->x) / 2.25f;
        if (game->options.brightness < 0)
            game->options.brightness = 0;
        if (game->options.brightness > 100)
            game->options.brightness = 100;
        sfRenderWindow_clear(game->window, sfBlack);
        options_menu_display(game, buttons, rect);
        sfRenderWindow_display(game->window);
    }
}

static void change_volume(game_t *game, sfVector2f *init_pos,
    button_t **buttons, sfRectangleShape *rect)
{
    sfEvent event = {0};
    sfVector2i Pos = {0};
    sfVector2f worldPos = {0};
    int level = game->options.volume;

    while (1) {
        if (slide_events(game->window, &event))
            return;
        Pos = sfMouse_getPositionRenderWindow(game->window);
        worldPos = sfRenderWindow_mapPixelToCoords(game->window, Pos, NULL);
        game->options.volume = level + (worldPos.x - init_pos->x) / 2.25f;
        if (game->options.volume < 0)
            game->options.volume = 0;
        if (game->options.volume > 100)
            game->options.volume = 100;
        sfRenderWindow_clear(game->window, sfBlack);
        options_menu_display(game, buttons, rect);
        sfRenderWindow_display(game->window);
    }
}

void slide(game_t *game, button_t **buttons, sfRectangleShape *rect)
{
    sfVector2i Pos = sfMouse_getPositionRenderWindow(game->window);
    sfVector2f worldPos = sfRenderWindow_mapPixelToCoords(game->window,
        Pos, NULL);

    if (worldPos.x > 975 + (game->options.brightness * 2.25) - 10 &&
        worldPos.x < 975 + (game->options.brightness * 2.25) + 10 &&
        worldPos.y > 575 && worldPos.y < 595){
        return change_brightness(game, &worldPos, buttons, rect);
    }
    if (worldPos.x > 975 + (game->options.sensitivity * 2.25) - 10 &&
        worldPos.x < 975 + (game->options.sensitivity * 2.25) + 10 &&
        worldPos.y > 660 && worldPos.y < 680){
        return change_sensitivity(game, &worldPos, buttons, rect);
    }
    if (worldPos.x > 975 + (game->options.volume * 2.25) - 10 &&
        worldPos.x < 975 + (game->options.volume * 2.25) + 10 &&
        worldPos.y > 740 && worldPos.y < 760){
        return change_volume(game, &worldPos, buttons, rect);
    }
}
