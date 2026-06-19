/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int is_hovering(sfRenderWindow *window, button_t *button)
{
    sfVector2i Pos = sfMouse_getPositionRenderWindow(window);
    sfVector2f worldPos = sfRenderWindow_mapPixelToCoords(window, Pos, NULL);
    sfFloatRect bounds = sfSprite_getGlobalBounds(button->sprite);

    if (sfFloatRect_contains(&bounds, worldPos.x, worldPos.y)) {
        return 1;
    } else {
        return 0;
    }
}

int manage_mouse_click(game_t *game, int *menu, button_t **buttons)
{
    void *params[NB_BUTTONS] = {menu,
        (void *[2]){game, buttons + 3},
        game->window, game->window, game->window};

    for (int i = 0; i < NB_BUTTONS; i = i + 1)
        if (is_hovering(game->window, buttons[i])){
            sfSprite_setTexture(buttons[i]->sprite, buttons[i]->textures[2], 0);
            sfRenderWindow_drawSprite(game->window,
                buttons[i]->sprite, NULL);
            sfRenderWindow_display(game->window);
            sfSleep(sfSeconds(0.1));
            return buttons[i]->function(params[i]);
        }
    for (int i = 0; i < NB_BUTTONS; i = i + 1)
        buttons[i]->selected = 0;
    return 0;
}

void select_buttons(button_t **buttons, sfEvent *event)
{
    if (!(event->key.code == sfKeyUp) && !(event->key.code == sfKeyDown))
        return;
    for (int i = 0; i < NB_BUTTONS; i = i + 1){
        if (buttons[i]->selected == 0)
            continue;
        buttons[i]->selected = 0;
        if (event->key.code == sfKeyUp && i > 0)
            buttons[i - 1]->selected = 1;
        if (event->key.code == sfKeyDown && i < NB_BUTTONS - 1)
            buttons[i + 1]->selected = 1;
        return;
    }
    buttons[event->key.code == sfKeyDown ? 0 : NB_BUTTONS - 1]->selected = 1;
}

static int exec_selected_button(game_t *game, int *menu, button_t **buttons)
{
    void *params[NB_BUTTONS] = {menu,
        (void *[2]){game, buttons + 3},
        game->window, game->window, game->window};

    for (int i = 0; i < NB_BUTTONS; i = i + 1)
        if (buttons[i]->selected == 1){
            sfSprite_setTexture(buttons[i]->sprite, buttons[i]->textures[2], i);
            sfRenderWindow_drawSprite(game->window,
                buttons[i]->sprite, NULL);
            sfRenderWindow_display(game->window);
            sfSleep(sfSeconds(0.1));
            return buttons[i]->function(params[i]);
        }
    return 0;
}

int manage_keyboard_menu(game_t *game,
    button_t **buttons,
    sfEvent *evt,
    int *menu)
{
    if (evt->key.code == sfKeyEscape){
        if (game->map_id == -1)
            sfRenderWindow_close(game->window);
        *menu = 0;
    }
    if (evt->key.code == sfKeyF11)
        return toggle_fullscreen(&game->window, &game->fullscreen);
    if (evt->key.code == sfKeyEnter)
        return exec_selected_button(game, menu, buttons);
    select_buttons(buttons, evt);
    return 0;
}

int analyse_menu_events(game_t *game, int *menu, button_t **buttons)
{
    sfEvent event = {0};

    while (sfRenderWindow_pollEvent(game->window, &event)){
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(game->window);
        if (event.type == sfEvtMouseButtonPressed &&
            event.mouseButton.button == sfMouseLeft)
            return manage_mouse_click(game, menu, buttons);
        if (event.type == sfEvtKeyPressed)
            return manage_keyboard_menu(game, buttons, &event, menu);
    }
    return 0;
}
