/*
** EPITECH PROJECT, 2025
** Wolf3D
** File description:
** Create
*/

#include "my.h"

int gun_init(gun_t *gun)
{
    gun->sheet = sfTexture_createFromFile("assets/shotgun.png", NULL);
    if (!gun->sheet)
        return -1;
    gun->sprite = sfSprite_create();
    if (!gun->sprite) {
        sfTexture_destroy(gun->sheet);
        return -1;
    }
    sfSprite_setTexture(gun->sprite, gun->sheet, sfTrue);
    gun->clock = sfClock_create();
    gun->state = GUN_IDLE;
    gun->ammo = MAX_AMMO;
    gun->frame = 0;
    return 0;
}

void gun_free(gun_t *gun)
{
    if (gun->sprite)
        sfSprite_destroy(gun->sprite);
    if (gun->sheet)
        sfTexture_destroy(gun->sheet);
    if (gun->clock)
        sfClock_destroy(gun->clock);
    gun->sprite = NULL;
    gun->sheet = NULL;
    gun->clock = NULL;
}
