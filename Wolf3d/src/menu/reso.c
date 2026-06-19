/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** resolution presets
*/

#include "my.h"

static const sfVector2u g_presets[] = {{1280, 720}, {1600, 900}, {1920, 1080}};

static const int NB_PRESETS = 3;

static sfColor get_preset_color(game_t *game, int i)
{
    sfVector2u sz = sfRenderWindow_getSize(game->window);

    if (sz.x == g_presets[i].x && sz.y == g_presets[i].y)
        return sfGreen;
    return sfWhite;
}

static float get_preset_x(sfVector2u *sz, int i)
{
    float total = NB_PRESETS * 130.0f + (NB_PRESETS - 1) * 20.0f;
    float start = sz->x / 2.0f - total / 2.0f;

    return start + i * 150.0f;
}

static void draw_preset(game_t *game, sfRectangleShape *rect,
    sfText *text, int i)
{
    sfVector2u sz = sfRenderWindow_getSize(game->window);
    char buf[32] = {0};
    float x = get_preset_x(&sz, i);
    float y = sz.y * 0.75f;

    sfRectangleShape_setSize(rect, (sfVector2f){130.0f, 40.0f});
    sfRectangleShape_setPosition(rect, (sfVector2f){x, y});
    sfRectangleShape_setFillColor(rect, sfBlack);
    sfRectangleShape_setOutlineColor(rect, get_preset_color(game, i));
    sfRectangleShape_setOutlineThickness(rect, 2.0f);
    sfRenderWindow_drawRectangleShape(game->window, rect, NULL);
    snprintf(buf, sizeof(buf), "%dx%d", g_presets[i].x, g_presets[i].y);
    sfText_setString(text, buf);
    sfText_setFillColor(text, get_preset_color(game, i));
    sfText_setPosition(text, (sfVector2f){x + 5.0f, y + 8.0f});
    sfRenderWindow_drawText(game->window, text, NULL);
}

void draw_resolution_presets(game_t *game, sfText *text,
    sfRectangleShape *rect)
{
    for (int i = 0; i < NB_PRESETS; i++)
        draw_preset(game, rect, text, i);
}

void set_resolution(game_t *game, unsigned int w, unsigned int h)
{
    sfRenderWindow_setSize(game->window, (sfVector2u){w, h});
    sfRenderWindow_setPosition(game->window, (sfVector2i){100, 100});
    game->fullscreen = 0;
}

static int apply_resolution(game_t *game, int i)
{
    sfRenderWindow_close(game->window);
    sfRenderWindow_destroy(game->window);
    game->window = sfRenderWindow_create(
        (sfVideoMode){g_presets[i].x, g_presets[i].y, 32},
        "wolf3d", sfClose | sfResize, NULL);
    sfRenderWindow_setFramerateLimit(game->window, 60);
    sfRenderWindow_setMouseCursorVisible(game->window, sfTrue);
    game->fullscreen = 0;
    return 2;
}

int click_resolution(game_t *game)
{
    sfVector2i mouse = sfMouse_getPositionRenderWindow(game->window);
    sfVector2u sz = sfRenderWindow_getSize(game->window);
    float y = sz.y * 0.75f;
    float x = 0.0f;

    for (int i = 0; i < NB_PRESETS; i++){
        x = get_preset_x(&sz, i);
        if (mouse.x >= x && mouse.x <= x + 130.0f &&
            mouse.y >= y && mouse.y <= y + 40.0f)
            return apply_resolution(game, i);
    }
    return 0;
}
