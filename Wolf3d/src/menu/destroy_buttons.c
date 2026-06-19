/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

void button_destroy(button_t *button)
{
    if (!button)
        return;
    for (int i = 0; i < 3; i = i + 1)
        if (button->textures[i] != NULL)
            sfTexture_destroy(button->textures[i]);
    free(button->textures);
    if (button->sprite)
        sfSprite_destroy(button->sprite);
    free(button);
}

void destroy_buttons(button_t **buttons, int nb)
{
    for (int i = 0; i < nb; i = i + 1)
        button_destroy(buttons[i]);
    free(buttons);
}
