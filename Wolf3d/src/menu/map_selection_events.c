/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int choose_selected_map(game_t *game, int *menu, button_t **buttons)
{
    int map = 0;
    void *params[3] = {game, &map, menu};

    for (int i = 0; i < NB_MAPS; i = i + 1)
        if (buttons[i]->selected == 1){
            sfSprite_setTexture(buttons[i]->sprite, buttons[i]->textures[2], i);
            sfRenderWindow_drawSprite(game->window,
                buttons[i]->sprite, NULL);
            sfRenderWindow_display(game->window);
            sfSleep(sfSeconds(0.2));
            map = i;
            return buttons[i]->function((void *)params);
        }
    return 0;
}

static void manage_mouse_click_select_map(game_t *game, int *menu,
    button_t **buttons)
{
    int map = 0;
    void *params[3] = {game, &map, menu};

    for (int i = 0; i < NB_MAPS; i = i + 1)
        if (is_hovering(game->window, buttons[i])){
            sfSprite_setTexture(buttons[i]->sprite, buttons[i]->textures[2], i);
            sfRenderWindow_drawSprite(game->window,
                buttons[i]->sprite, NULL);
            sfRenderWindow_display(game->window);
            map = i;
            buttons[i]->function((void *)params);
            return sfSleep(sfSeconds(0.3));
        }
    for (int i = 0; i < NB_MAPS; i = i + 1)
        buttons[i]->selected = 0;
}

static void select_maps_buttons(button_t **buttons, sfEvent *event)
{
    if (!(event->key.code == sfKeyLeft) && !(event->key.code == sfKeyRight))
        return;
    for (int i = 0; i < NB_MAPS; i = i + 1){
        if (buttons[i]->selected == 0)
            continue;
        buttons[i]->selected = 0;
        if (event->key.code == sfKeyLeft && i > 0)
            buttons[i - 1]->selected = 1;
        if (event->key.code == sfKeyRight && i < NB_MAPS - 1)
            buttons[i + 1]->selected = 1;
        return;
    }
    buttons[event->key.code == sfKeyRight ? 0 : NB_MAPS - 1]->selected = 1;
}

static int manage_keyboard_select_maps(game_t *game,
    button_t **buttons,
    sfEvent *evt,
    int *menu)
{
    if (evt->key.code == sfKeyF11)
        return toggle_fullscreen(&game->window, &game->fullscreen);
    if (evt->key.code == sfKeyEnter)
        return choose_selected_map(game, menu, buttons);
    select_maps_buttons(buttons, evt);
    return 0;
}

static int handle_mouse_map_selection(game_t *game, int *menu,
    button_t **buttons, button_t *save_btn)
{
    void *params[3] = {game, NULL, menu};

    if (is_hovering(game->window, save_btn))
        return save_btn->function((void *)params);
    manage_mouse_click_select_map(game, menu, buttons);
    return 0;
}

int analyse_map_selection_events(game_t *game, int *menu,
    button_t **buttons, button_t *save_btn)
{
    sfEvent event = {0};

    while (sfRenderWindow_pollEvent(game->window, &event)){
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(game->window);
        if (event.type == sfEvtMouseButtonPressed &&
            event.mouseButton.button == sfMouseLeft)
            return handle_mouse_map_selection(game, menu, buttons, save_btn);
        if (event.type == sfEvtKeyPressed)
            return manage_keyboard_select_maps(game, buttons, &event, menu);
    }
    return 0;
}
