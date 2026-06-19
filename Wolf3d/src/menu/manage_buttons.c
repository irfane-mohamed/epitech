/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

void scale_buttons(button_t **buttons, float x, float y)
{
    sfSprite_setScale(buttons[3]->sprite, (sfVector2f){x * 7.0f, y * 7.0f});
    for (int i = 0; i < NB_BUTTONS - 2; i = i + 1)
        sfSprite_setScale(buttons[i]->sprite, (sfVector2f){x, y});
}

void select_button(sfRenderWindow *window, button_t **buttons, int nb_buttons)
{
    int hover[50] = {0};

    for (int i = 0; i < nb_buttons; i = i + 1){
        hover[i] = is_hovering(window, buttons[i]);
        if (hover[i])
            break;
    }
    if (hover[0] || hover[1] || hover[2] || hover[3] || hover[4]){
        for (int i = 0; i < nb_buttons; i = i + 1)
            buttons[i]->selected = 0;
        for (int i = 0; i < nb_buttons; i = i + 1)
            buttons[i]->selected = hover[i] ? 1 : 0;
    }
}

void color_button(button_t *button)
{
    if (button->selected == 1)
        sfSprite_setTexture(button->sprite, button->textures[1], sfFalse);
    else
        sfSprite_setTexture(button->sprite, button->textures[0], sfFalse);
}

void draw_buttons(sfRenderWindow *window, button_t **buttons, int nb_buttons)
{
    for (int i = 0; i < nb_buttons; i = i + 1){
        select_button(window, buttons, nb_buttons);
        color_button(buttons[i]);
        sfRenderWindow_drawSprite(window, buttons[i]->sprite, NULL);
    }
}

void position_main_menu_buttons(sfRenderWindow *window, button_t **buttons)
{
    sfFloatRect bounds = {0};
    sfVector2f scale = {0};
    sfVector2u winSize = sfRenderWindow_getSize(window);

    for (int i = 0; i < 3; i = i + 1){
        bounds = sfSprite_getLocalBounds(buttons[i]->sprite);
        scale = sfSprite_getScale(buttons[i]->sprite);
        sfSprite_setPosition(buttons[i]->sprite, (sfVector2f){
                (winSize.x / 2.0f) - (bounds.width * scale.x / 2.0f),
                (winSize.y / 2.0f) - (
                    (bounds.height * scale.y + 20.0f) * 3 / 2.0f
                ) + (i * (bounds.height * scale.y + 20.0f)) + 75
        });
    }
}
