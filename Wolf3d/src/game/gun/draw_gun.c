/*
** EPITECH PROJECT, 2026
** Wolf3D
** File description:
** Shotgun display and state machine
*/
#include "my.h"

static const frame_t g_idle = {
    {20, 16, 63, 87},
    {31.5f, 70.f}
};

static const frame_t g_fire[FIRE_FRAMES] = {
    {{91, 8, 84, 105}, {42.f, 85.f}},
    {{189, 2, 94, 111}, {47.f, 90.f}},
    {{295, 0, 105, 114}, {52.f, 92.f}}
};

static const frame_t g_reload[RELOAD_FRAMES] = {
    {{0, 112, 104, 116}, {52.f, 95.f}},
    {{131, 117, 73, 107}, {36.f, 90.f}},
    {{293, 224, 141, 121}, {70.f, 100.f}},
    {{152, 233, 124, 101}, {62.f, 85.f}},
    {{18, 253, 129, 81}, {64.f, 65.f}},
    {{34, 347, 85, 128}, {42.f, 105.f}},
    {{146, 351, 102, 121}, {51.f, 100.f}},
    {{290, 386, 127, 81}, {63.f, 65.f}},
    {{35, 494, 117, 81}, {58.f, 65.f}}
};

void gun_fire(gun_t *gun, game_t *game)
{
    if (gun->state != GUN_IDLE || gun->ammo <= 0)
        return;
    gun->ammo--;
    gun->state = GUN_FIRING;
    gun->frame = 0;
    sfClock_restart(gun->clock);
    shoot(game);
}

void gun_reload(gun_t *gun, game_t *game)
{
    if (gun->state == GUN_FIRING || gun->state == GUN_RELOADING)
        return;
    if (gun->ammo == MAX_AMMO)
        return;
    gun->state = GUN_RELOADING;
    gun->frame = 0;
    sfClock_restart(gun->clock);
    reload(game);
}

static void update_firing(gun_t *gun)
{
    sfTime t = sfClock_getElapsedTime(gun->clock);

    if (t.microseconds < FRAME_MS * 1000)
        return;
    sfClock_restart(gun->clock);
    gun->frame++;
    if (gun->frame < FIRE_FRAMES)
        return;
    gun->frame = 0;
    gun->state = (gun->ammo == 0) ? GUN_EMPTY : GUN_IDLE;
}

static void update_reloading(gun_t *gun)
{
    sfTime t = sfClock_getElapsedTime(gun->clock);

    if (t.microseconds < FRAME_MS * 1000)
        return;
    sfClock_restart(gun->clock);
    gun->frame++;
    if (gun->frame < RELOAD_FRAMES)
        return;
    gun->frame = 0;
    gun->ammo = MAX_AMMO;
    gun->state = GUN_IDLE;
}

void gun_update(gun_t *gun)
{
    if (gun->state == GUN_FIRING)
        update_firing(gun);
    if (gun->state == GUN_RELOADING)
        update_reloading(gun);
}

void draw_gun(sfRenderWindow *window, gun_t *gun)
{
    sfVector2u sz = sfRenderWindow_getSize(window);
    float scale = (sz.x / 640.0f) * GUN_SCALE;
    frame_t frame = g_idle;
    sfVector2f pos;

    if (gun->state == GUN_FIRING)
        frame = g_fire[gun->frame];
    else if (gun->state == GUN_RELOADING)
        frame = g_reload[gun->frame];
    sfSprite_setTextureRect(gun->sprite, frame.rect);
    sfSprite_setOrigin(gun->sprite, frame.origin);
    sfSprite_setScale(gun->sprite, (sfVector2f){scale, scale});
    pos.x = sz.x / 2.0f;
    pos.y = sz.y - 15.0f;
    sfSprite_setPosition(gun->sprite, pos);
    sfRenderWindow_drawSprite(window, gun->sprite, NULL);
}
