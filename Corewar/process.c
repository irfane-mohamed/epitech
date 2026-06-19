/*
** EPITECH PROJECT, 2026
** process.c
** File description:
** process.c
*/

#include "corewar.h"
#include <stdlib.h>
#include <stdio.h>

char *get_player_type(vm_t *vm, int player_number)
{
    for (int i = 0; i < vm->nb_players; i++) {
        if (vm->players[i].number == player_number) {
            return vm->players[i].name;
        }
    }
    return "unknown";
}

static void op_live(vm_t *vm, process_t *process)
{
    process->pc += 1;
    my_printf("The player %d(%s) is alive.\n",
        process->player_number,
        get_player_type(vm, process->player_number));
    process->last_live = vm->cycle;
    for (int i = 0; i < vm->nb_players; i += 1) {
        if (vm->players[i].number == process->player_number) {
            vm->players[i].last_live = vm->cycle;
            break;
        }
    }
    vm->nbr_live += 1;
    process->pc += 4;
}

static void get_ops(void (**ops)(vm_t *, process_t *))
{
    ops[0] = NULL;
    ops[1] = op_live;
    ops[2] = op_ld;
    ops[3] = NULL;
    ops[4] = NULL;
    ops[5] = NULL;
    ops[6] = NULL;
    ops[7] = NULL;
    ops[8] = NULL;
    ops[9] = op_zjmp;
    ops[10] = NULL;
    ops[11] = NULL;
    ops[12] = NULL;
    ops[13] = NULL;
    ops[14] = NULL;
    ops[15] = NULL;
    ops[16] = NULL;
}

process_t *create_process(int player_number, int pc)
{
    process_t *process = malloc(sizeof(process_t));

    if (!process)
        return NULL;
    for (int i = 0; i < REG_NUMBER; i++)
        process->regs[i] = 0;
    process->regs[0] = player_number;
    process->pc = pc;
    process->carry = 0;
    process->player_number = player_number;
    process->last_live = 1;
    process->next = NULL;
    return process;
}

void add_process(process_t **processes, process_t *new)
{
    process_t *tmp = *processes;

    if (!*processes) {
        *processes = new;
        return;
    }
    while (tmp->next)
        tmp = tmp->next;
    tmp->next = new;
}

void execute_process(vm_t *vm, process_t *process)
{
    void (*ops[17])(vm_t *, process_t *);
    unsigned char op = 0;

    get_ops(ops);
    op = vm->memory[process->pc % MEM_SIZE];
    if (op > 0 && op <= 16 && ops[op] != NULL)
        ops[op](vm, process);
    else if (op > 0 && op <= 16)
        skip_instruction(vm, process, op);
    else
        process->pc++;
}
