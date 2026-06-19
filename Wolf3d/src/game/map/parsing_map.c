/*
** EPITECH PROJECT, 2026
** wold3d
** File description:
** wold3d
*/
#include "my.h"

int parse_buff(player_t *player, map_t *map, char *buffer, int i)
{
    int check = 0;

    for (int j = 0; buffer[j]; j++) {
        if (buffer[j] == 'P') {
            player->x = j * TILE_SIZE + TILE_SIZE / 2;
            player->y = i * TILE_SIZE + TILE_SIZE / 2;
            buffer[j] = '0';
            check++;
        }
        if (buffer[j] == 'B') {
            map->barrels[map->nb_barrels].x = j * TILE_SIZE + TILE_SIZE / 2;
            map->barrels[map->nb_barrels].y = i * TILE_SIZE + TILE_SIZE / 2;
            map->barrels[map->nb_barrels].active = 1;
            map->nb_barrels++;
            buffer[j] = '0';
        }
    }
    return check;
}

int parse_map(map_t *map, player_t *player, const char *path)
{
    FILE *fp = fopen(path, "r");
    char buffer[1024] = {0};
    int player_found = 0;
    int i = 0;

    if (!fp)
        return -1;
    while (fgets(buffer, 1024, fp)) {
        buffer[strcspn(buffer, "\n")] = '\0';
        player_found += parse_buff(player, map, buffer, i);
        map->map[i] = strdup(buffer);
        if (!map->map[i])
            return -1;
        i++;
    }
    map->map[i] = NULL;
    if (!player_found)
        return -1;
    fclose(fp);
    return 0;
}

int load_map(map_t *map, player_t *player, const char *path)
{
    FILE *fp = fopen(path, "r");
    char buffer[1024] = {0};
    int first_line = 1;

    if (!fp)
        return -1;
    while (fgets(buffer, 1024, fp)) {
        if (first_line) {
            map->width = strlen(buffer) - 1;
            first_line = 0;
        }
        map->height++;
    }
    fclose(fp);
    map->map = malloc(sizeof(char *) * (map->height + 1));
    if (!map->map)
        return -1;
    return parse_map(map, player, path);
}
