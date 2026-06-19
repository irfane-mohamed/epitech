/*
** EPITECH PROJECT, 2026
** Wolf3D
** File description:
** Textured wall and floor rendering
*/

#include "my.h"

static float get_wall_tex_x(hit_t *hit, sfVector2u *tex_size)
{
    float wall_x;

    if (hit->is_vertical)
        wall_x = fmodf(hit->point.y, TILE_SIZE) / TILE_SIZE;
    else
        wall_x = fmodf(hit->point.x, TILE_SIZE) / TILE_SIZE;
    return wall_x * (float)tex_size->x;
}

static void append_wall_quad(sfVertexArray *va, wall_col_t *col)
{
    sfColor c = col->light_color;
    sfVertex v0 = {{(float)col->x, col->top}, c, {col->tex_x, 0}};
    sfVertex v1 = {{(float)(col->x + 1), col->top}, c, {col->tex_x + 1, 0}};
    sfVertex v2 = {{(float)(col->x + 1), col->bottom}, c,
        {col->tex_x + 1, col->tex_h}};
    sfVertex v3 = {{(float)col->x, col->bottom}, c, {col->tex_x, col->tex_h}};

    sfVertexArray_append(va, v0);
    sfVertexArray_append(va, v1);
    sfVertexArray_append(va, v2);
    sfVertexArray_append(va, v3);
}

static wall_col_t make_col(game_t *game, hit_t *hit,
    unsigned int i, float dist)
{
    unsigned int h = sfRenderWindow_getSize(game->window).y;
    sfVector2u tex_size = game->textures.wall ?
        sfTexture_getSize(game->textures.wall) : (sfVector2u){64, 64};
    float line_h = (TILE_SIZE * h) / dist;

    return (wall_col_t){(int)i, (h - line_h) / 2.0f,
        (h + line_h) / 2.0f, get_wall_tex_x(hit, &tex_size),
        (float)tex_size.y, hit->is_vertical,
        compute_light(game, dist, i, hit->is_vertical)};
}

static void process_column(sfVertexArray *va, game_t *game,
    unsigned int i, float angle)
{
    hit_t hit = raycast_ext(&game->player, angle, &game->map);
    float dist = sqrtf(powf(hit.point.x - game->player.x, 2)
        + powf(hit.point.y - game->player.y, 2));
    wall_col_t col;

    dist *= cosf(angle - game->player.angle);
    dist = (dist < 0.1f) ? 0.1f : dist;
    col = make_col(game, &hit, i, dist);
    append_wall_quad(va, &col);
}

void draw_textured_walls(sfRenderWindow *window, game_t *game)
{
    unsigned int w = sfRenderWindow_getSize(window).x;
    float angle_step = game->player.fov / w;
    float current_angle = game->player.angle - game->player.fov / 2;
    sfVertexArray *va = sfVertexArray_create();
    sfRenderStates states = {sfBlendAlpha, sfTransform_Identity,
        game->textures.wall, NULL};

    sfVertexArray_setPrimitiveType(va, sfQuads);
    for (unsigned int i = 0; i < w; i++) {
        process_column(va, game, i, current_angle);
        current_angle += angle_step;
    }
    sfRenderWindow_drawVertexArray(window, va, &states);
    sfVertexArray_destroy(va);
}

static floor_ctx_t make_floor_ctx(game_t *game,
    sfVector2u *sz, sfVector2u *tsz)
{
    float a = game->player.angle;
    float fov = game->player.fov;
    floor_ctx_t ctx;

    ctx.lx = cosf(a - fov / 2);
    ctx.ly = sinf(a - fov / 2);
    ctx.rx = cosf(a + fov / 2);
    ctx.ry = sinf(a + fov / 2);
    ctx.px = game->player.x / TILE_SIZE;
    ctx.py = game->player.y / TILE_SIZE;
    ctx.tsz = *tsz;
    ctx.sz = *sz;
    return ctx;
}

static void add_row_quad(sfVertexArray *va, floor_ctx_t *ctx,
    unsigned int y)
{
    float half_h = ctx->sz.y / 2.0f;
    float dist = half_h / (y - half_h);
    float fx0 = ctx->px + dist * ctx->lx;
    float fy0 = ctx->py + dist * ctx->ly;
    float fx1 = ctx->px + dist * ctx->rx;
    float fy1 = ctx->py + dist * ctx->ry;
    float bright = dist * 60.0f;
    sfColor col = {0};

    if (bright > 55.0f)
        bright = 55.0f;
    col = sfColor_fromRGB((int)bright, (int)bright, (int)bright);
    sfVertexArray_append(va, (sfVertex){{0, (float)y}, col,
            {fx0 * ctx->tsz.x, fy0 * ctx->tsz.y}});
    sfVertexArray_append(va, (sfVertex){{(float)ctx->sz.x, (float)y}, col,
            {fx1 * ctx->tsz.x, fy1 * ctx->tsz.y}});
    sfVertexArray_append(va, (sfVertex){{(float)ctx->sz.x, (float)(y + 1)}, col,
            {fx1 * ctx->tsz.x, fy1 * ctx->tsz.y}});
    sfVertexArray_append(va, (sfVertex){{0, (float)(y + 1)}, col,
            {fx0 * ctx->tsz.x, fy0 * ctx->tsz.y}});
}

static void draw_ceiling(sfRenderWindow *window, sfVector2u *sz)
{
    sfRectangleShape *rect = sfRectangleShape_create();

    if (!rect)
        return;
    sfRectangleShape_setSize(rect, (sfVector2f){(float)sz->x, sz->y / 2.0f});
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(5, 5, 8));
    sfRenderWindow_drawRectangleShape(window, rect, NULL);
    sfRectangleShape_destroy(rect);
}

static void draw_floor(sfRenderWindow *window, game_t *game,
    sfVector2u *sz)
{
    sfVector2u tsz = game->textures.floor ?
        sfTexture_getSize(game->textures.floor) : (sfVector2u){64, 64};
    sfVertexArray *va = sfVertexArray_create();
    sfRenderStates states = {sfBlendAlpha, sfTransform_Identity,
        game->textures.floor, NULL};
    floor_ctx_t ctx = make_floor_ctx(game, sz, &tsz);

    sfVertexArray_setPrimitiveType(va, sfQuads);
    for (unsigned int y = sz->y / 2 + 1; y < sz->y; y++)
        add_row_quad(va, &ctx, y);
    sfRenderWindow_drawVertexArray(window, va, &states);
    sfVertexArray_destroy(va);
}

void draw_floor_ceiling(sfRenderWindow *window, game_t *game)
{
    sfVector2u sz = sfRenderWindow_getSize(window);

    draw_ceiling(window, &sz);
    draw_floor(window, game, &sz);
}
