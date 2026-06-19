/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

static button_t *create_load_save_button(void)
{
    button_t *btn = create_button(
        "assets/menu/buttons/load_save.png",
        "assets/menu/buttons/load_save1.png",
        "assets/menu/buttons/load_save2.png",
        &load_save_btn);

    if (!btn)
        return NULL;
    sfSprite_setScale(btn->sprite, (sfVector2f){0.15f, 0.15f});
    return btn;
}

static void position_load_save(sfRenderWindow *window, button_t *btn,
    button_t **map_buttons)
{
    sfFloatRect map_bounds = sfSprite_getGlobalBounds(map_buttons[0]->sprite);
    sfFloatRect save_bounds = sfSprite_getGlobalBounds(btn->sprite);
    sfVector2u sz = sfRenderWindow_getSize(window);
    float y = map_bounds.top + map_bounds.height + 15.0f;

    sfSprite_setPosition(btn->sprite, (sfVector2f)
        {sz.x / 2.0f - save_bounds.width / 2.0f, y});
}

int create_map_buttons_sprites(button_t **buttons)
{
    buttons[0] = create_button("assets/menu/buttons/maps/1-1.png",
        "assets/menu/buttons/maps/1-2.png", "assets/menu/buttons/maps/1-3.png",
        &choose_map);
    buttons[1] = create_button("assets/menu/buttons/maps/2-1.png",
        "assets/menu/buttons/maps/2-2.png", "assets/menu/buttons/maps/2-3.png",
        &choose_map);
    buttons[2] = create_button("assets/menu/buttons/maps/3-1.png",
        "assets/menu/buttons/maps/3-2.png", "assets/menu/buttons/maps/3-3.png",
        &choose_map);
    for (int i = 0; i < NB_MAPS; i = i + 1)
        if (!buttons[i]){
            button_destroy(buttons[0]);
            button_destroy(buttons[1]);
            button_destroy(buttons[2]);
            return 1;
        }
    return 0;
}

button_t **create_map_buttons(void)
{
    button_t **buttons = malloc(sizeof(button_t *) * NB_MAPS);

    if (!buttons)
        return NULL;
    if (create_map_buttons_sprites(buttons) != 0){
        free(buttons);
        return NULL;
    }
    return buttons;
}

void position_map_buttons(sfRenderWindow *window, button_t **buttons)
{
    sfVector2u window_size = sfRenderWindow_getSize(window);
    float button_width = sfSprite_getGlobalBounds(buttons[0]->sprite).width;
    float spacing = 20.0f;
    float total_width = (NB_MAPS * button_width) + ((NB_MAPS - 1) * spacing);
    float start_x = (window_size.x - total_width) / 2.0f;
    float y_pos = window_size.y / 2.0f - button_width / 2.0f;
    float x_pos = 0.0f;

    for (int i = 0; i < NB_MAPS; i++) {
        x_pos = start_x + (i * (button_width + spacing));
        sfSprite_setPosition(buttons[i]->sprite, (sfVector2f){x_pos, y_pos});
    }
}

static void draw_save_btn(sfRenderWindow *window, button_t *btn)
{
    if (is_hovering(window, btn))
        sfSprite_setTexture(btn->sprite, btn->textures[1], sfFalse);
    else
        sfSprite_setTexture(btn->sprite, btn->textures[0], sfFalse);
    sfRenderWindow_drawSprite(window, btn->sprite, NULL);
}

static int init_map_selection(game_t *game, button_t ***buttons,
    button_t **save_btn)
{
    *buttons = create_map_buttons();
    *save_btn = create_load_save_button();
    if (!*buttons || !*save_btn)
        return 1;
    position_map_buttons(game->window, *buttons);
    position_load_save(game->window, *save_btn, *buttons);
    return 0;
}

int map_selection_screen(game_t *game)
{
    int menu = 1;
    int value = 0;
    button_t **buttons = NULL;
    button_t *save_btn = NULL;

    if (init_map_selection(game, &buttons, &save_btn))
        return 1;
    while (menu && !value && sfRenderWindow_isOpen(game->window)){
        sfRenderWindow_clear(game->window, sfYellow);
        draw_buttons(game->window, buttons, NB_MAPS);
        draw_save_btn(game->window, save_btn);
        value = analyse_map_selection_events(game, &menu, buttons, save_btn);
        if (!value)
            sfRenderWindow_display(game->window);
    }
    sfMusic_stop(game->music[0]);
    destroy_buttons(buttons, NB_MAPS);
    button_destroy(save_btn);
    return value;
}
