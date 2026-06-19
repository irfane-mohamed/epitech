/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** barrel system
*/

#include "my.h"

static float get_barrel_dist(game_t *game, barrel_t *barrel)
{
    float dx = barrel->x - game->player.x;
    float dy = barrel->y - game->player.y;

    return sqrtf(dx * dx + dy * dy);
}

static int is_barrel_in_sight(game_t *game, barrel_t *barrel)
{
    float dx = barrel->x - game->player.x;
    float dy = barrel->y - game->player.y;
    float angle = atan2f(dy, dx);
    float diff = angle - game->player.angle;

    while (diff > M_PI)
        diff -= 2 * M_PI;
    while (diff < -M_PI)
        diff += 2 * M_PI;
    return fabsf(diff) < 0.1f;
}

void shoot_barrels(game_t *game)
{
    float best_dist = 999999.0f;
    int best = -1;
    float dist = 0.0f;

    for (int i = 0; i < game->map.nb_barrels; i++){
        if (!game->map.barrels[i].active)
            continue;
        dist = get_barrel_dist(game, &game->map.barrels[i]);
        if (dist < best_dist &&
            is_barrel_in_sight(game, &game->map.barrels[i])){
            best_dist = dist;
            best = i;
        }
    }
    if (best != -1 && best_dist < TILE_SIZE * 5){
        game->map.barrels[best].active = 0;
        spawn_particles(&game->particles,
            &(sfVector2f){game->map.barrels[best].x, game->map.barrels[best].y},
            &game->gun);
    }
}

static float get_barrel_screen_x(game_t *game, barrel_t *barrel,
    sfVector2u *sz)
{
    float dx = barrel->x - game->player.x;
    float dy = barrel->y - game->player.y;
    float angle = atan2f(dy, dx) - game->player.angle;

    while (angle > M_PI)
        angle -= 2 * M_PI;
    while (angle < -M_PI)
        angle += 2 * M_PI;
    return (sz->x / 2.0f) * (1.0f + angle / (game->player.fov / 2.0f));
}

static void draw_barrel(sfRenderWindow *window, game_t *game,
    barrel_t *barrel, sfSprite *sprite)
{
    sfVector2u sz = sfRenderWindow_getSize(window);
    float dx = barrel->x - game->player.x;
    float dy = barrel->y - game->player.y;
    float dist = sqrtf(dx * dx + dy * dy);
    float scale = (TILE_SIZE * sz.y) / (dist * 64.0f) * 0.08f;
    float screen_x = get_barrel_screen_x(game, barrel, &sz);
    sfFloatRect bounds = sfSprite_getLocalBounds(sprite);

    if (dist < 1.0f || fabsf(screen_x - sz.x / 2.0f) > sz.x / 2.0f)
        return;
    sfSprite_setScale(sprite, (sfVector2f){scale, scale});
    sfSprite_setPosition(sprite,
        (sfVector2f){screen_x - (bounds.width * scale / 2.0f),
            (sz.y / 2.0f) - (bounds.height * scale / 2.0f) + (sz.y * 0.15f)});
    sfRenderWindow_drawSprite(window, sprite, NULL);
}

void draw_barrels(sfRenderWindow *window, game_t *game)
{
    sfTexture *tex = sfTexture_createFromFile(
        "assets/wolftex/pics/barrel.png", NULL);
    sfSprite *sprite = sfSprite_create();

    if (!tex || !sprite){
        if (tex)
            sfTexture_destroy(tex);
        if (sprite)
            sfSprite_destroy(sprite);
        return;
    }
    sfSprite_setTexture(sprite, tex, sfTrue);
    for (int i = 0; i < game->map.nb_barrels; i++)
        if (game->map.barrels[i].active)
            draw_barrel(window, game, &game->map.barrels[i], sprite);
    sfSprite_destroy(sprite);
    sfTexture_destroy(tex);
}
