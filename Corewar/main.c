/*
** EPITECH PROJECT, 2026
** main.c
** File description:
** main.c
*/

#include "corewar.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

static void init(vm_t *vm, args_t *args)
{
    vm->cycle = 0;
    vm->cycle_to_die = CYCLE_TO_DIE;
    vm->nbr_live = 0;
    vm->dump = args->dump;
    vm->nb_players = args->nb_players;
    vm->processes = NULL;
}

static void help(char **argv)
{
    if (argv[1][0] == '-' && argv[1][1] == 'h') {
        write(1, "USAGE\n", 6);
        write(1, "./corewar [-dump nbr_cycle] [[-n prog_number] ", 47);
        write(1, "[-a load_address] prog_name] ...\n", 34);
        write(1, "DESCRIPTION\n", 12);
        write(1, "-dump nbr_cycle dumps the state of the virtual machine ", 50);
        write(1, "the nbr_cycle execution\n", 24);
        write(1, "-n prog_number sets the next program’s number. ", 50);
        write(1, "By default, the first free number in the parameter\n", 52);
        write(1, "order\n-a load_address ", 23);
        write(1, "sets the next program’s loading address. ", 44);
        write(1, "When no address is specified, optimize the ", 44);
        write(1, "addresses so that the processes are as far away ", 49);
        write(1, "from each other as possible. The addresses are ", 48);
        write(1, "MEM_SIZE modulo.\n", 18);
        exit(0);
    }
}

int main(int argc, char **argv)
{
    args_t args = {0};
    vm_t *vm = malloc(sizeof(vm_t));

    if (!vm)
        return 84;
    if (argc < 2)
        return 84;
    help(argv);
    parse_args(argc, argv, &args);
    set_address(&args);
    init(vm, &args);
    for (int i = 0; i < args.nb_players; i += 1) {
        vm->players[i].number = args.numbers[i];
        load_champion(args.files[i], vm->memory, args.addresses[i],
            &vm->players[i]);
        add_process(&vm->processes, create_process(args.numbers[i],
                args.addresses[i]));
    }
    run_vm(vm);
    return 0;
}
