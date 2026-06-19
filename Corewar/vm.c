/*
** EPITECH PROJECT, 2026
** vm.c
** File description:
** vm.c
*/

#include "corewar.h"
#include <stdio.h>
#include <stdlib.h>

static void under_check_alive(vm_t *vm, process_t **tmp, process_t **prev)
{
    process_t *to_free = NULL;

    if ((*tmp)->last_live < vm->cycle - vm->cycle_to_die) {
        if (*prev)
            (*prev)->next = (*tmp)->next;
        else
            vm->processes = (*tmp)->next;
        to_free = *tmp;
        *tmp = *prev ? (*prev)->next : vm->processes;
        free(to_free);
    } else {
        *prev = *tmp;
        *tmp = (*tmp)->next;
    }
}

// void check_alive(vm_t *vm)
// {
//     process_t *tmp = vm->processes;
//     process_t *prev = NULL;

//     while (tmp)
//         under_check_alive(vm, &tmp, &prev);
//     if (vm->nbr_live >= NBR_LIVE)
//         vm->cycle_to_die -= CYCLE_DELTA;
//     vm->nbr_live = 0;
// }

void check_alive(vm_t *vm)
{
    process_t *tmp = vm->processes;
    process_t *prev = NULL;

    while (tmp)
        under_check_alive(vm, &tmp, &prev);
    if (vm->nbr_live >= NBR_LIVE)
        vm->cycle_to_die -= CYCLE_DELTA;
    if (vm->cycle_to_die <= 0)  // protection
        vm->cycle_to_die = 1;
    vm->nbr_live = 0;
}

// static void under_cycle(vm_t *vm, process_t *tmp)
// {
//     while (tmp) {
//         execute_process(vm, tmp);
//         tmp = tmp->next;
//     }
//     if (vm->cycle % vm->cycle_to_die == 0) {
//         check_alive(vm);
//     }
//     if (vm->dump != -1 && vm->cycle == vm->dump) {
//         dump_vm(vm);
//         exit(0);
//     }
// }
static void under_cycle(vm_t *vm, process_t *tmp)
{
    while (tmp) {
        execute_process(vm, tmp);
        tmp = tmp->next;
    }
}

void print_winner(vm_t *vm)
{
    int i = 0;
    int last = -1;

    while (i < vm->nb_players) {
        if (vm->players[i].last_live >= last) {
            last = vm->players[i].last_live;
        }
        i += 1;
    }
    i = 0;
    while (i < vm->nb_players) {
        if (vm->players[i].last_live == last) {
            my_printf("The player %d(%s) has won.\n",
                vm->players[i].number,
                vm->players[i].name);
        }
        i += 1;
    }
}

// void run_vm(vm_t *vm)
// {
//     process_t *tmp = NULL;

//     while (vm->processes) {
//         vm->cycle += 1;
//         tmp = vm->processes;
//         under_cycle(vm, tmp);
//         if (vm->cycle % vm->cycle_to_die == 0)
//             check_alive(vm);
//         if (vm->dump != -1 && vm->cycle == vm->dump) {
//             dump_vm(vm);
//             return;
//         }
//     }
//     print_winner(vm);
// }
void run_vm(vm_t *vm)
{
    int next_check = vm->cycle_to_die; // prochain cycle de vérification

    while (vm->processes) {
        vm->cycle += 1;
        under_cycle(vm, vm->processes);
        if (vm->cycle >= next_check) {
            check_alive(vm);
            next_check = vm->cycle + vm->cycle_to_die; // recalcule après réduction
        }
        if (vm->dump != -1 && vm->cycle == vm->dump) {
            dump_vm(vm);
            return;
        }
    }
    print_winner(vm);
}