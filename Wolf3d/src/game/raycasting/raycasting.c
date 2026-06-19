/*
** EPITECH PROJECT, 2026
** wold3d
** File description:
** wold3d
*/
#include "my.h"

static void init_vertical(player_t *player, float angle, ray_step_t *r)
{
    r->fx = floor(player->x / TILE_SIZE) * TILE_SIZE;
    r->sx = TILE_SIZE;
    r->sy = TILE_SIZE * tan(angle);
    if (cos(angle) > 0)
        r->fx += TILE_SIZE;
    else {
        r->sx = -TILE_SIZE;
        r->sy = -(r->sy);
    }
    if (cos(angle) < 0)
        r->fx -= 0.0001f;
    r->fy = player->y + (r->fx - player->x) * tan(angle);
}

static void init_horizontal(player_t *player, float angle, ray_step_t *r)
{
    r->fy = floor(player->y / TILE_SIZE) * TILE_SIZE;
    r->sy = TILE_SIZE;
    r->sx = TILE_SIZE / tan(angle);
    if (sin(angle) > 0)
        r->fy += TILE_SIZE;
    else {
        r->sy = -TILE_SIZE;
        r->sx = -(r->sx);
    }
    if (sin(angle) < 0)
        r->fy -= 0.0001f;
    r->fx = player->x + (r->fy - player->y) / tan(angle);
}

static sfVector2f find_wall_hit(player_t *player, ray_step_t *r, map_t *map)
{
    float x = r->fx;
    float y = r->fy;
    int tx = 0;
    int ty = 0;

    while (x >= 0 && y >= 0
        && x < map->width * TILE_SIZE
        && y < map->height * TILE_SIZE) {
        tx = (int)(x / TILE_SIZE);
        ty = (int)(y / TILE_SIZE);
        if (map->map[ty][tx] == '1')
            return (sfVector2f){x, y};
        x += r->sx;
        y += r->sy;
    }
    return (sfVector2f){player->x, player->y};
}

sfVector2f vertical_hit(player_t *player, float angle, map_t *map)
{
    ray_step_t r = {0.0f, 0.0f, 0.0f, 0.0f};

    init_vertical(player, angle, &r);
    return find_wall_hit(player, &r, map);
}

sfVector2f horizontal_hit(player_t *player, float angle, map_t *map)
{
    ray_step_t r = {0.0f, 0.0f, 0.0f, 0.0f};

    init_horizontal(player, angle, &r);
    return find_wall_hit(player, &r, map);
}

sfVector2f raycast(player_t *player, float angle, map_t *map)
{
    sfVector2f v_hit = vertical_hit(player, angle, map);
    sfVector2f h_hit = horizontal_hit(player, angle, map);
    float dist_h = sqrt(pow(h_hit.x - player->x, 2)
        + pow(h_hit.y - player->y, 2));
    float dist_v = sqrt(pow(v_hit.x - player->x, 2)
        + pow(v_hit.y - player->y, 2));

    if (dist_h == 0 && dist_v == 0)
        return (sfVector2f){player->x, player->y};
    if (dist_h == 0)
        return v_hit;
    if (dist_v == 0)
        return h_hit;
    if (dist_h < dist_v)
        return h_hit;
    return v_hit;
}

hit_t raycast_ext(player_t *player, float angle, map_t *map)
{
    sfVector2f v_hit = vertical_hit(player, angle, map);
    sfVector2f h_hit = horizontal_hit(player, angle, map);
    float dh = sqrtf(powf(h_hit.x - player->x, 2)
        + powf(h_hit.y - player->y, 2));
    float dv = sqrtf(powf(v_hit.x - player->x, 2)
        + powf(v_hit.y - player->y, 2));

    if (dh == 0 && dv == 0)
        return (hit_t){{player->x, player->y}, 0};
    if (dh == 0)
        return (hit_t){v_hit, 1};
    if (dv == 0)
        return (hit_t){h_hit, 0};
    if (dh < dv)
        return (hit_t){h_hit, 0};
    return (hit_t){v_hit, 1};
}
