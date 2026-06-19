/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** save system
*/

#include "my.h"

void save_game(game_t *game)
{
    FILE *fp = fopen("save.dat", "wb");
    save_t save = {0};

    if (!fp)
        return;
    save = (save_t){game->map_id, game->player.x, game->player.y,
        game->player.angle, game->gun.ammo, game->options.flashlight};
    fwrite(&save, sizeof(save_t), 1, fp);
    fclose(fp);
}

int load_save(game_t *game)
{
    FILE *fp = fopen("save.dat", "rb");
    save_t save = {0};

    if (!fp)
        return 0;
    if (fread(&save, sizeof(save_t), 1, fp) != 1){
        fclose(fp);
        return 0;
    }
    fclose(fp);
    game->map_id = save.map_id;
    game->player.x = save.player_x;
    game->player.y = save.player_y;
    game->player.angle = save.player_angle;
    game->gun.ammo = save.ammo;
    game->options.flashlight = save.flashlight;
    return 1;
}
