/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

static int draw_elements(game_t *game, button_t **buttons,
    sfRectangleShape *rect)
{
    draw_buttons(game->window, buttons, 1);
    draw_sound_switch(game, rect, 0);
    draw_map_switch(game, rect, 0);
    draw_birghtness_slider(game, rect);
    draw_sensitivity_slider(game, rect);
    draw_volume_slider(game, rect);
    return draw_sliders_and_res(game, rect);
}

int options_menu_display(game_t *game, button_t **buttons,
    sfRectangleShape *rect)
{
    if (game == NULL || buttons == NULL)
        return 1;
    if (render_background(game, "assets/menu/options_background.png"))
        return 1;
    return draw_elements(game, buttons, rect);
}

static int is_hovering_rect(sfRenderWindow *window, sfFloatRect *rect)
{
    sfVector2i Pos = sfMouse_getPositionRenderWindow(window);
    sfVector2f worldPos = sfRenderWindow_mapPixelToCoords(window, Pos, NULL);

    if (sfFloatRect_contains(rect, worldPos.x, worldPos.y))
        return 1;
    else
        return 0;
}

int move_map_switch(game_t *game, button_t **buttons, sfFloatRect *switch_rect,
    sfRectangleShape *rect)
{
    float switch_x = game->options.show_map ? 1057 : 972;

    while (game->options.show_map ? switch_x >= 972 : switch_x < 1057) {
        sfRenderWindow_clear(game->window, sfBlack);
        if (render_background(game, "assets/menu/options_background.png"))
            return 1;
        draw_buttons(game->window, buttons, 1);
        draw_map_switch(game, rect, 1);
        switch_x += game->options.show_map ? -10 : 10;
        sfRectangleShape_setPosition(rect, (sfVector2f){switch_x,
                switch_rect->top + 5});
        sfRenderWindow_drawRectangleShape(game->window, rect, NULL);
        draw_sound_switch(game, rect, 0);
        draw_birghtness_slider(game, rect);
        draw_sensitivity_slider(game, rect);
        draw_volume_slider(game, rect);
        sfRenderWindow_display(game->window);
    }
    return switch_rect->top == 481 ? show_map((void *)game)
        : sound_toggle((void *[]){game});
}

int move_sound_switch(game_t *game, button_t **buttons,
    sfFloatRect *switch_rect, sfRectangleShape *rect)
{
    float switch_x = game->options.play_sound ? 1057 : 972;

    while (game->options.play_sound ? switch_x >= 972 : switch_x < 1057) {
        sfRenderWindow_clear(game->window, sfBlack);
        if (render_background(game, "assets/menu/options_background.png"))
            return 1;
        draw_buttons(game->window, buttons, 1);
        draw_sound_switch(game, rect, 1);
        switch_x += game->options.play_sound ? -10 : 10;
        sfRectangleShape_setPosition(rect, (sfVector2f){switch_x,
                switch_rect->top + 5});
        sfRenderWindow_drawRectangleShape(game->window, rect, NULL);
        draw_map_switch(game, rect, 0);
        draw_birghtness_slider(game, rect);
        draw_sensitivity_slider(game, rect);
        draw_volume_slider(game, rect);
        sfRenderWindow_display(game->window);
    }
    return switch_rect->top == 393 ? sound_toggle((void *[]){game})
        : show_map((void *)game);
}

static int options_menu_click(game_t *game, sfEvent *event, button_t **buttons,
    sfRectangleShape *rect)
{
    sfFloatRect switch_rect[2] = {{967, 393, 126, 40},
        {967, 481, 126, 40}};

    if (game == NULL || event == NULL || buttons == NULL)
        return 1;
    if (event->mouseButton.button == sfMouseLeft &&
        is_hovering(game->window, buttons[0]))
        return buttons[0]->function((void *[]){game,
                buttons[0]->textures[buttons[0]->selected], NULL});
    if (is_hovering_rect(game->window, &switch_rect[0]))
        return move_sound_switch(game, buttons, &switch_rect[0], rect);
    if (is_hovering_rect(game->window, &switch_rect[1]))
        return move_map_switch(game, buttons, &switch_rect[1], rect);
    click_resolution(game);
    slide(game, buttons, rect);
    return 0;
}

static int options_menu_key(game_t *game, sfKeyEvent *event, int *menu)
{
    if (event->code == sfKeyEscape) {
        *menu = 0;
        return 0;
    }
    if (event->code == sfKeyF11){
        return toggle_fullscreen(&game->window, &game->fullscreen);
    }
    return 0;
}

static int handle_click_event(game_t *game, sfEvent *event,
    menu_params_t *params)
{
    int val = options_menu_click(game, event, params->buttons,
        params->rect);

    if (val == 2)
        *params->menu = 0;
    return val == 2 ? 0 : val;
}

int options_menu_events(game_t *game, int *menu, button_t **buttons,
    sfRectangleShape *rect)
{
    sfEvent event;
    menu_params_t params = {buttons, rect, menu};

    if (game == NULL || menu == NULL || buttons == NULL)
        return 1;
    while (sfRenderWindow_pollEvent(game->window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(game->window);
        if (event.type == sfEvtMouseButtonPressed)
            return handle_click_event(game, &event, &params);
        if (event.type == sfEvtKeyPressed)
            return options_menu_key(game, &event.key, menu);
    }
    return 0;
}

int options_menu(game_t *game, button_t **buttons)
{
    int menu = 1;
    sfRectangleShape *rect = sfRectangleShape_create();

    if (!rect)
        return 1;
    while (menu && sfRenderWindow_isOpen(game->window)){
        sfRenderWindow_clear(game->window, sfBlack);
        if (options_menu_events(game, &menu, buttons, rect) ||
            options_menu_display(game, buttons, rect)){
            sfRectangleShape_destroy(rect);
            return 1;
        }
        sfRenderWindow_display(game->window);
    }
    sfRectangleShape_destroy(rect);
    return 0;
}
