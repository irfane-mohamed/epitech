/*
** EPITECH PROJECT, 2026
** wold3d
** File description:
** wold3d
*/
#include "my.h"

static void draw_ray(sfRenderWindow *window, player_t *player, ray_t *ray)
{
    sfVertex line[2] = {0};
    sfVector2f hit = {0};

    line[0].position = (sfVector2f){player->x, player->y};
    line[0].color = sfRed;
    hit = raycast(player, ray->angle, ray->map);
    line[1].position = hit;
    line[1].color = sfRed;
    sfRenderWindow_drawPrimitives(window, line, 2, sfLines, NULL);
}

void draw_rays(sfRenderWindow *window, player_t *player, map_t *map)
{
    float ray_length = sqrt(
        (map->width * TILE_SIZE) * (map->width * TILE_SIZE) +
        (map->height * TILE_SIZE) * (map->height * TILE_SIZE)
    );
    float angle_step = player->fov / N_RAYS;
    float ray_angle = player->angle - player->fov / 2;
    ray_t ray = {0, ray_length, map};

    for (int i = 0; i < N_RAYS; i++) {
        ray.angle = ray_angle;
        draw_ray(window, player, &ray);
        ray_angle += angle_step;
    }
}
