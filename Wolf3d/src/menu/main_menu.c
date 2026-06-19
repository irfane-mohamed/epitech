/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

void display_menu(game_t *game, int *menu, int *value, button_t **buttons)
{
    while (*menu && !*value && sfRenderWindow_isOpen(game->window)){
        update_music(game, 0);
        sfRenderWindow_clear(game->window, sfWhite);
        *value = render_background(game, "./assets/menu/background.png");
        if (*value)
            return;
        draw_buttons(game->window, buttons, NB_BUTTONS);
        *value = analyse_menu_events(game, menu, buttons);
        if (!*value)
            sfRenderWindow_display(game->window);
    }
}

static int create_credits(button_t **buttons)
{
    buttons[4] = create_button("assets/menu/buttons/credits.png",
        "assets/menu/buttons/credits.png",
        "assets/menu/buttons/credits.png",
        &credits);
    if (!buttons[4])
        return 1;
    return 0;
}

static int create_logo(button_t **buttons)
{
    buttons[3] = create_button("assets/menu/buttons/Wolf3D.png",
        "assets/menu/buttons/Wolf3D.png",
        "assets/menu/buttons/Wolf3D.png",
        &logo_func);
    if (!buttons[3])
        return 1;
    return 0;
}

button_t **create_buttons(void)
{
    button_t **buttons = create_main_buttons();

    if (!buttons)
        return NULL;
    if (create_logo(buttons) == 1){
        destroy_buttons(buttons, 5);
        return NULL;
    }
    if (create_credits(buttons) == 1){
        destroy_buttons(buttons, 5);
        return NULL;
    }
    return buttons;
}

static void position_logo(sfRenderWindow *window, button_t **buttons)
{
    sfFloatRect bounds = sfSprite_getLocalBounds(buttons[3]->sprite);
    sfVector2f scale = sfSprite_getScale(buttons[3]->sprite);
    sfVector2u winsize = sfRenderWindow_getSize(window);
    sfVector2f pos = {0};

    pos.x = winsize.x / 2 - (bounds.width * scale.x / 2);
    pos.y = winsize.y / 10;
    sfSprite_setPosition(buttons[3]->sprite, pos);
}

static void position_credits(sfRenderWindow *window, button_t **buttons)
{
    sfFloatRect bounds = sfSprite_getLocalBounds(buttons[4]->sprite);
    sfVector2f scale = sfSprite_getScale(buttons[4]->sprite);
    sfVector2u winsize = sfRenderWindow_getSize(window);
    sfVector2f pos = {0};

    pos.x = winsize.x - bounds.width * scale.x;
    pos.y = winsize.y - bounds.height * scale.y;
    sfSprite_setPosition(buttons[4]->sprite, pos);
}

static void position_buttons(sfRenderWindow *window, button_t **buttons)
{
    position_logo(window, buttons);
    position_main_menu_buttons(window, buttons);
    position_credits(window, buttons);
}

static int exit_menu(game_t *game, int *value)
{
    sfVector2u size = sfRenderWindow_getSize(game->window);

    if (game->map_id != -1){
        sfRenderWindow_setMouseCursorVisible(game->window, sfFalse);
        sfMusic_play(game->music[1]);
        sfMusic_stop(game->music[0]);
    }
    size.x /= 2;
    size.y /= 2;
    sfMouse_setPositionRenderWindow((sfVector2i){size.x, size.y}, game->window);
    if (*value || !(sfRenderWindow_isOpen(game->window)) ||
        game->map_id != -1)
        return *value;
    return map_selection_screen(game);
}

int main_menu(game_t *game)
{
    int menu = 1;
    int value = 0;
    button_t **buttons = create_buttons();

    if (!buttons)
        return 1;
    if (game->map_id != -1){
        sfMusic_pause(game->music[1]);
        update_music(game, 0);
    }
    scale_buttons(buttons, 0.25f, 0.25f);
    position_buttons(game->window, buttons);
    if (game->options.play_sound)
        sfMusic_play(game->music[0]);
    sfRenderWindow_setMouseCursorVisible(game->window, sfTrue);
    display_menu(game, &menu, &value, buttons);
    destroy_buttons(buttons, NB_BUTTONS);
    return exit_menu(game, &value);
}
