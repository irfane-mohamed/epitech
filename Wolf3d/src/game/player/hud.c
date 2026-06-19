/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** HUD display
*/

#include "my.h"

static sfText *create_hud_text(sfFont *font, unsigned int size)
{
    sfText *text = sfText_create();

    if (!text)
        return NULL;
    sfText_setFont(text, font);
    sfText_setCharacterSize(text, size);
    sfText_setFillColor(text, sfWhite);
    sfText_setOutlineColor(text, sfBlack);
    sfText_setOutlineThickness(text, 2.0f);
    return text;
}

static void position_hud_text(sfRenderWindow *window, sfText *text, int line)
{
    sfVector2u sz = sfRenderWindow_getSize(window);
    sfFloatRect bounds = sfText_getLocalBounds(text);

    sfText_setPosition(text, (sfVector2f){sz.x - bounds.width - 20.0f,
            10.0f + line * 40.0f});
}

static void draw_hud_line(sfRenderWindow *window, sfText *text,
    char *str, int line)
{
    sfText_setString(text, str);
    position_hud_text(window, text, line);
    sfRenderWindow_drawText(window, text, NULL);
}

static void position_hud_bottom_right(sfRenderWindow *window, sfText *text)
{
    sfVector2u sz = sfRenderWindow_getSize(window);
    sfFloatRect bounds = sfText_getLocalBounds(text);

    sfText_setPosition(text, (sfVector2f){sz.x - bounds.width - 20.0f,
            sz.y - bounds.height - 50.0f});
}

static void set_ammo_text(char *buf, int size, gun_t *gun)
{
    if (gun->ammo == 0)
        snprintf(buf, size, "PRESS [R] TO RELOAD");
    else
        snprintf(buf, size, "--MUNITION--\n\t\t\t%d I 2", gun->ammo);
}

void draw_hud(sfRenderWindow *window, game_t *game)
{
    sfFont *font = sfFont_createFromFile("assets/fonts.ttf");
    sfText *text = NULL;
    char buf[32] = {0};

    if (!font)
        return;
    text = create_hud_text(font, 40);
    if (!text){
        sfFont_destroy(font);
        return;
    }
    snprintf(buf, sizeof(buf), "HP: %d I 10", game->player.health);
    draw_hud_line(window, text, buf, 0);
    set_ammo_text(buf, sizeof(buf), &game->gun);
    sfText_setString(text, buf);
    position_hud_bottom_right(window, text);
    sfRenderWindow_drawText(window, text, NULL);
    sfText_destroy(text);
    sfFont_destroy(font);
}
