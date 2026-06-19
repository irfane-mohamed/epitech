/*
** EPITECH PROJECT, 2026
** op_tabs.c
** File description:
** op_tabs.c
*/

#include "corewar.h"
#include <stdlib.h>
#include <stdio.h>

static short swap_short(short n)
{
    return ((n >> 8) & 0xFF) | ((n << 8) & 0xFF00);
}

// void op_zjmp(vm_t *vm, process_t *process)
// {
//     short offset = 0;
//     int jump_from = 0;

//     jump_from = process->pc;
//     process->pc += 1;
//     offset = (short)swap_short(*(short *)(vm->memory + process->pc % MEM_SIZE));
//     if (process->carry == 1)
//         process->pc = (jump_from + offset) % MEM_SIZE;
//     else
//         process->pc += 2;
// }

void op_zjmp(vm_t *vm, process_t *process)
{
    short offset = 0;
    int jump_from = 0;

    jump_from = process->pc;
    process->pc += 1;
    offset = (short)swap_short(*(short *)(vm->memory + process->pc % MEM_SIZE));
    if (process->carry == 1)
        process->pc = ((jump_from + offset) % MEM_SIZE + MEM_SIZE) % MEM_SIZE;
    else
        process->pc += 2;
}

void op_ld(vm_t *vm, process_t *process)
{
    int value = 0;
    int reg = 0;

    process->pc += 1;
    process->pc += 1;
    value = swap_int(*(int *)(vm->memory + process->pc % MEM_SIZE));
    process->pc += 4;
    reg = vm->memory[process->pc % MEM_SIZE];
    process->pc += 1;
    if (reg >= 1 && reg <= REG_NUMBER) {
        process->regs[reg - 1] = value;
        process->carry = (value == 0) ? 1 : 0;
    }
}

static void op_st(vm_t *vm, process_t *process)
{
    int         ocp;
    int         src;
    int         dst;

    process->pc++;
    ocp = vm->memory[process->pc % MEM_SIZE];
    process->pc++;
    src = vm->memory[process->pc % MEM_SIZE];
    process->pc++;
    dst = vm->memory[process->pc % MEM_SIZE];
    process->pc++;
    if (src >= 1 && src <= REG_NUMBER && dst >= 1 && dst <= REG_NUMBER)
        process->regs[dst - 1] = process->regs[src - 1];
    else if (src >= 1 && src <= REG_NUMBER)
        *(int *)(vm->memory + (process->pc + dst) % MEM_SIZE) =
            swap_int(process->regs[src - 1]);
    (void)ocp;
}