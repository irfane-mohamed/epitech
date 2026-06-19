/*
** EPITECH PROJECT, 2026
** set_address.c
** File description:
** set_address.c
*/

#include "corewar.h"

void set_address(args_t *args)
{
    int spacing = MEM_SIZE / args->nb_players;
    int i = 0;

    while (i < args->nb_players) {
        if (args->addresses[i] == -1)
            args->addresses[i] = i * spacing;
        i += 1;
    }
}
