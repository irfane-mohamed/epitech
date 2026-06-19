/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

void free_game(game_t *game)
{
    if (game->map.map) {
        for (int i = 0; i < game->map.height; i++)
            free(game->map.map[i]);
        free(game->map.map);
    }
    sfRenderWindow_destroy(game->window);
    sfMusic_destroy(game->music[0]);
    sfMusic_destroy(game->music[1]);
    sfSound_destroy(game->sounds[0]);
    sfSoundBuffer_destroy(game->sound_buffers[0]);
    sfSound_destroy(game->sounds[1]);
    sfSoundBuffer_destroy(game->sound_buffers[1]);
    free(game);
}

int manage_keyboard(game_t *game, sfEvent *evt)
{
    if (evt->key.code == sfKeyF11)
        return toggle_fullscreen(&game->window, &game->fullscreen);
    return 0;
}

static game_t *create_sounds(game_t *game)
{
    game->sound_buffers[0] = sfSoundBuffer_createFromFile(
        "assets/sounds/shoot.ogx");
    game->sound_buffers[1] = sfSoundBuffer_createFromFile(
        "assets/sounds/reload.mp3");
    game->sounds[0] = sfSound_create();
    game->sounds[1] = sfSound_create();
    if (!game->sound_buffers[0] || !game->sound_buffers[1] ||
        !game->sounds[0] || !game->sounds[1]) {
        free_game(game);
        return NULL;
    }
    sfSound_setBuffer(game->sounds[0], game->sound_buffers[0]);
    sfSound_setBuffer(game->sounds[1], game->sound_buffers[1]);
    return game;
}

game_t *create_music(game_t *game)
{
    game->music[0] = sfMusic_createFromFile("assets/music/menu.mp3");
    game->music[1] = sfMusic_createFromFile("assets/music/game.mp3");
    if (!game->music[0] || !game->music[1]) {
        if (game->music[0])
            sfMusic_destroy(game->music[0]);
        if (game->music[1])
            sfMusic_destroy(game->music[1]);
        sfRenderWindow_destroy(game->window);
        free(game);
        return NULL;
    }
    return create_sounds(game);
}

static void init_options(game_t *game)
{
    game->options = (options_t){0};
    game->options.play_sound = 1;
    game->options.volume = 50;
}

game_t *init_game(void)
{
    game_t *game = malloc(sizeof(game_t));

    if (!game)
        return NULL;
    game->window = sfRenderWindow_create(sfVideoMode_getDesktopMode(),
        "wolf3d", sfClose | sfFullscreen, NULL);
    if (!game->window){
        free(game);
        return NULL;
    }
    game->fullscreen = 1;
    game->map_id = -1;
    game->map = (map_t){0};
    game->player = (player_t){0};
    init_options(game);
    sfRenderWindow_setFramerateLimit(game->window, 60);
    return create_music(game);
}

int main(void)
{
    game_t *game = NULL;

    if (!getenv("DISPLAY"))
        return write(2, "DISPLAY environement variable not set.\n", 40) + 44;
    game = init_game();
    if (!game)
        return 84;
    if (main_menu(game) != 0){
        free_game(game);
        return 84;
    }
    if (sfRenderWindow_isOpen(game->window))
        if (run_game(game) != 0){
            free_game(game);
            return 84;
        }
    free_game(game);
    return 0;
}
