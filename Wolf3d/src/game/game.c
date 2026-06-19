/*
** EPITECH PROJECT, 2026
** wold3d
** File description:
** game logic
*/

#include "my.h"

static void handle_game_keypress(game_t *game, sfKeyEvent *key)
{
    if (key->code == sfKeyM)
        game->options.show_map = !game->options.show_map;
    if (key->code == sfKeyL)
        game->options.flashlight = !game->options.flashlight;
    if (key->code == sfKeyEscape)
        pause_menu(game);
    if (key->code == sfKeyR)
        gun_reload(&game->gun, game);
}

static void handle_mouse_press(game_t *game, sfMouseButtonEvent *btn)
{
    sfVector2u sz = sfRenderWindow_getSize(game->window);
    sfVector2f pos = {sz.x / 2.0f + 15.0f, sz.y * 0.72f};

    if (btn->button == sfMouseLeft){
        gun_fire(&game->gun, game);
        spawn_particles(&game->particles, &pos, &game->gun);
        shoot_barrels(game);
    }
}

static void analyse_game_events(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(game->window);
        if (event.type == sfEvtKeyPressed) {
            handle_game_keypress(game, &event.key);
            manage_keyboard(game, &event);
        }
        if (event.type == sfEvtMouseButtonPressed)
            handle_mouse_press(game, &event.mouseButton);
    }
}

static void render_game(game_t *game)
{
    sfRenderWindow_clear(game->window, sfBlack);
    draw_3d_view(game->window, game);
    draw_barrels(game->window, game);
    draw_gun(game->window, &game->gun);
    update_particles(&game->particles);
    draw_particles(game->window, &game->particles);
    draw_hud(game->window, game);
    if (game->options.show_map) {
        draw_map(game->window, &game->map);
        draw_rays(game->window, &game->player, &game->map);
        draw_player(game->window, &game->player);
    }
    sfRenderWindow_display(game->window);
}

char *map_choice(int map)
{
    if (map == 0)
        return "src/game/map/map_files/map_1.map";
    if (map == 1)
        return "src/game/map/map_files/map_2.map";
    if (map == 2)
        return "src/game/map/map_files/map_3.map";
    return NULL;
}

static void game_loop(game_t *game)
{
    while (sfRenderWindow_isOpen(game->window)) {
        update_music(game, 1);
        sfRenderWindow_setMouseCursorVisible(game->window, sfFalse);
        analyse_game_events(game);
        update_player(game);
        gun_update(&game->gun);
        render_game(game);
    }
    save_game(game);
    sfRenderWindow_setMouseCursorVisible(game->window, sfTrue);
}

int run_game(game_t *game)
{
    char *path = map_choice(game->map_id);
    sfVector2u sz = {0};

    if (!path || load_map(&game->map, &game->player, path) == -1
        || gun_init(&game->gun) == -1)
        return 84;
    init_textures(game);
    init_particles(&game->particles);
    sz = sfRenderWindow_getSize(game->window);
    sfMouse_setPositionRenderWindow((sfVector2i){sz.x / 2, sz.y / 2},
        game->window);
    game->player.fov = M_PI / 3;
    game->player.health = 10;
    sfMusic_play(game->music[1]);
    game_loop(game);
    sfMusic_stop(game->music[1]);
    gun_free(&game->gun);
    free_particles(&game->particles);
    free_textures(game);
    return 0;
}
