/*
** EPITECH PROJECT, 2026
** print_info.c
** File description:
** print_info.c
*/

#include "corewar.h"
#include <stdio.h>
#include <stdlib.h>
#include "printf/my.h"
#include <unistd.h>

void print_mem_header(void)
{
    int i = 0;

    write(1, "00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F ", 48);
    write(1, "10 11 12 13 14 15 16 17 18 19 1A 1B 1C 1D 1E 1F\n", 48);
    while (i < 32) {
        write(1, "-- ", 3);
        i += 1;
    }
    write(1, "\n", 1);
}

static void print_hex(int n, int len)
{
    char hex[] = "0123456789ABCDEF";
    char buf[9];
    int i = len - 1;

    buf[len] = '\0';
    while (i >= 0) {
        buf[i] = hex[n % 16];
        n /= 16;
        i -= 1;
    }
    write(1, buf, len);
}

static void print_address(int addr)
{
    print_hex(addr, 8);
    write(1, ":", 1);
}

static void print_byte(unsigned char byte)
{
    print_hex(byte, 2);
}

static void dump_memory(vm_t *vm)
{
    int i = 0;

    my_printf("Memory:");
    print_mem_header();
    while (i < MEM_SIZE) {
        if (i % 32 == 0) {
            write(1, "\n", 1);
            print_address(i);
            write(1, " ", 1);
        }
        print_byte(vm->memory[i]);
        if (i % 32 != 31)
            write(1, " ", 1);
        i += 1;
    }
}

void dump_one_process(process_t *process, vm_t *vm)
{
    int i = 0;
    char *name = get_player_type(vm, process->player_number);

    write(1, name, my_strlen(name));
    write(1, "(", 1);
    my_printf("%d", process->player_number);
    write(1, "): alive\n", 9);
    while (i < REG_NUMBER) {
        write(1, "r", 1);
        my_printf("%d", i + 1);
        write(1, " : ", 3);
        print_hex(process->regs[i], 8);
        i += 1;
    }
    write(1, "\nPC : ", 6);
    print_hex(process->pc, 8);
    write(1, "carry: ", 7);
    my_printf("%d\n", process->carry);
}

static void dump_registers(vm_t *vm)
{
    process_t *tmp = vm->processes;

    while (tmp) {
        dump_one_process(tmp, vm);
        tmp = tmp->next;
    }
}

void dump_vm(vm_t *vm)
{
    my_printf("Cycle: %d\n", vm->cycle);
    write(1, "Registers:\n", 11);
    dump_registers(vm);
    dump_memory(vm);
}
