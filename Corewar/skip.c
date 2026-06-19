/*
** EPITECH PROJECT, 2026
** skip.c
** File description:
** skip.c
*/

#include "corewar.h"
#include <stdlib.h>
#include <stdio.h>

static int has_ocp(int op)
{
    int i = 0;

    while (i < op_tab[op].nbr_args) {
        if (op_tab[op].type[i] & (T_REG | T_DIR | T_IND) &&
            op_tab[op].type[i] != T_DIR &&
            op_tab[op].type[i] != T_REG &&
            op_tab[op].type[i] != T_IND)
            return 1;
        i++;
    }
    return 0;
}

static int get_ocp_arg_size(unsigned char ocp, int arg_index)
{
    int type = (ocp >> (6 - arg_index * 2)) & 3;

    if (type == 1)
        return 1;
    if (type == 2)
        return 2;
    if (type == 3)
        return 2;
    return 0;
}

static int get_arg_size(int type)
{
    if (type == T_REG)
        return 1;
    if (type == T_DIR)
        return 4;
    if (type == T_IND)
        return 2;
    return 0;
}

static int get_skip_size(vm_t *vm, process_t *process, int op)
{
    int i = 0;
    int size = 0;
    unsigned char ocp = vm->memory[(process->pc + 1) % MEM_SIZE];

    while (i < op_tab[op].nbr_args) {
        size += get_ocp_arg_size(ocp, i);
        i += 1;
    }
    return size;
}

static int get_no_ocp_size(int op)
{
    int i = 0;
    int size = 0;

    while (i < op_tab[op].nbr_args) {
        size += get_arg_size(op_tab[op].type[i]);
        i++;
    }
    return size;
}

void skip_instruction(vm_t *vm, process_t *process, int op)
{
    int size = 1;

    if (has_ocp(op))
        size += 1 + get_skip_size(vm, process, op);
    else
        size += get_no_ocp_size(op);
    process->pc += size;
}
