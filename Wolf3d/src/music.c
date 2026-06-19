/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

void update_music(game_t *game, int music_id)
{
    sfMusic_setVolume(game->music[0], game->options.volume);
    sfMusic_setVolume(game->music[1], game->options.volume);
    sfSound_setVolume(game->sounds[0], game->options.volume);
    sfSound_setVolume(game->sounds[1], game->options.volume);
    if (game->options.play_sound &&
        sfMusic_getStatus(game->music[music_id]) != 2)
        sfMusic_play(game->music[music_id]);
    if (!game->options.play_sound &&
        sfMusic_getStatus(game->music[music_id]) == 2)
        sfMusic_pause(game->music[music_id]);
}
