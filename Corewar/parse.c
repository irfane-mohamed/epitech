/*
** EPITECH PROJECT, 2026
** parse.c
** File description:
** parse.c
*/

#include "corewar.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

void init_args(args_t *args)
{
    args->dump = -1;
    args->nb_players = 0;
    for (int i = 0; i < 4; i += 1) {
        args->files[i] = NULL;
        args->numbers[i] = i + 1;
        args->addresses[i] = -1;
    }
}

static void little_parse_dump(int *i, char **argv, args_t *args)
{
    if (my_strcmp(argv[*i], "-dump") == 0) {
        args->dump = my_atoi(argv[*i + 1]);
        *i += 2;
    } else if (my_strcmp(argv[*i], "-n") == 0) {
        args->numbers[args->nb_players] = my_atoi(argv[*i + 1]);
        *i += 2;
    }
}

static void parse_a(int *i, char **arg, args_t *args)
{
    if (my_strcmp(arg[*i], "-a") == 0) {
        args->addresses[args->nb_players] = my_atoi(arg[*i + 1]);
        *i += 2;
    } else {
        args->files[args->nb_players] = arg[*i];
        args->nb_players += 1;
        *i += 1;
    }
}

void parse_args(int argc, char **argv, args_t *args)
{
    int i = 1;

    init_args(args);
    while (i < argc) {
        if (my_strcmp(argv[i], "-dump") == 0) {
            little_parse_dump(&i, argv, args);
        } else {
            parse_a(&i, argv, args);
        }
    }
}
