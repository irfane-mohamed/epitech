/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** load save button function
*/

#include "my.h"

int load_save_btn(void *param)
{
    game_t *game = (game_t *)(((void **)param)[0]);
    int *menu = (int *)(((void **)param)[2]);

    if (load_save(game) == 0){
        write(1, "No save found.\n", 15);
        return 0;
    }
    *menu = 0;
    return 0;
}
