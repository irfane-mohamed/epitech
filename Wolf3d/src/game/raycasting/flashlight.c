/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** flashlight
*/

#include "my.h"

static float get_cone_factor(unsigned int i, unsigned int w)
{
    float center_ratio = (float)i / (float)w - 0.5f;
    float cone = 1.0f - fabsf(center_ratio) * 2.0f;

    return cone * cone;
}

static int clamp_brightness(int b)
{
    if (b < 0)
        return 0;
    if (b > 255)
        return 255;
    return b;
}

static int flashlight_brightness(float dist, float cone)
{
    float att = (300.0f / (dist + 1.0f)) * cone;

    if (att > 1.0f)
        att = 1.0f;
    return (int)(att * 255.0f);
}

static int ambient_brightness(float dist)
{
    float att = 30.0f / (dist + 1.0f);

    if (att > 0.12f)
        att = 0.12f;
    return (int)(att * 255.0f);
}

sfColor compute_light(game_t *game, float dist, unsigned int i, int is_vertical)
{
    unsigned int w = sfRenderWindow_getSize(game->window).x;
    float cone = get_cone_factor(i, w);
    int b;

    if (game->options.flashlight)
        b = flashlight_brightness(dist, cone);
    else
        b = ambient_brightness(dist);
    if (!is_vertical)
        b = (int)(b * 0.75f);
    b = clamp_brightness(b);
    return sfColor_fromRGB(b, b, b);
}
