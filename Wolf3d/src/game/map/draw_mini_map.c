/*
** EPITECH PROJECT, 2026
** wold3d
** File description:
** minimap drawing
*/
#include "my.h"

static int is_valid_row(char *row)
{
    for (int j = 0; row[j]; j++)
        if (row[j] != '1' && row[j] != '0')
            return 0;
    return 1;
}

static int is_valid_map(map_t *map)
{
    for (int i = 0; i < map->height; i++)
        if (!is_valid_row(map->map[i]))
            return 0;
    return 1;
}

static void draw_tile(sfRectangleShape *rect,
    sfRenderWindow *window, char tile, tile_pos_t *pos)
{
    sfVector2f position = {pos->j * TILE_SIZE, pos->i * TILE_SIZE};
    sfColor color = (tile == '1') ? sfWhite : sfBlack;

    sfRectangleShape_setPosition(rect, position);
    sfRectangleShape_setFillColor(rect, color);
    sfRenderWindow_drawRectangleShape(window, rect, NULL);
}

int draw_map(sfRenderWindow *window, map_t *map)
{
    sfRectangleShape *rect = NULL;

    if (!is_valid_map(map))
        return 1;
    rect = sfRectangleShape_create();
    if (!rect)
        return 1;
    sfRectangleShape_setSize(rect, (sfVector2f){TILE_SIZE, TILE_SIZE});
    for (int i = 0; i < map->height; i++)
        for (int j = 0; j < map->width; j++)
            draw_tile(rect, window, map->map[i][j], &(tile_pos_t){i, j});
    sfRectangleShape_destroy(rect);
    return 0;
}
