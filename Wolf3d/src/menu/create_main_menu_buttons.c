/*
** EPITECH PROJECT, 2026
** wolf3d
** File description:
** wolf3d
*/

#include "my.h"

int assign_button_textures(button_t *button,
    char *texture,
    char *selected,
    char *clicked)
{
    button->textures = malloc(sizeof(sfTexture *) * NB_BUTTONS);
    if (!button->textures){
        free(button);
        return 1;
    }
    button->textures[0] = sfTexture_createFromFile(texture, NULL);
    button->textures[1] = sfTexture_createFromFile(selected, NULL);
    button->textures[2] = sfTexture_createFromFile(clicked, NULL);
    button->sprite = sfSprite_create();
    if (!button->textures[0] ||
        !button->textures[1] ||
        !button->textures[2] ||
        !button->sprite){
        button_destroy(button);
        return 1;
    }
    sfSprite_setTexture(button->sprite, button->textures[0], sfTrue);
    return 0;
}

button_t *create_button(char *texture,
    char *selected,
    char *clicked,
    int(*function)(void *))
{
    button_t *button = malloc(sizeof(button_t));

    if (!button)
        return NULL;
    button->function = function;
    button->textures = NULL;
    button->sprite = NULL;
    if (assign_button_textures(button,
            texture,
            selected,
            clicked) == 1){
        return NULL;
    }
    button->selected = 0;
    return button;
}

button_t **create_main_buttons(void)
{
    button_t **buttons = malloc(sizeof(button_t *) * NB_BUTTONS);

    if (!buttons)
        return NULL;
    buttons[0] = create_button("./assets/menu/buttons/play.png",
        "./assets/menu/buttons/play1.png",
        "./assets/menu/buttons/play2.png", &play);
    buttons[1] = create_button("./assets/menu/buttons/Options.png",
        "./assets/menu/buttons/Options1.png",
        "./assets/menu/buttons/Options2.png", &options);
    buttons[2] = create_button("./assets/menu/buttons/Quit.png",
        "./assets/menu/buttons/Quit1.png",
        "./assets/menu/buttons/Quit2.png", &quit);
    if (!buttons[0] || !buttons[1] || !buttons[2]){
        destroy_buttons(buttons, NB_BUTTONS);
        return NULL;
    }
    return buttons;
}
