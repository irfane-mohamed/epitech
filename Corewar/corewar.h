/*
** EPITECH PROJECT, 2026
** corewar.h
** File description:
** corewar.h
*/

#ifndef COREWAR_H
    #define COREWAR_H

    #include "op.h"
    #include "printf/my.h"

typedef struct player_s {
    int number;
    char name[PROG_NAME_LENGTH + 1];
    int last_live;
} player_t;

typedef struct process_s {
    int regs[REG_NUMBER];
    int pc;
    int carry;
    int player_number;
    int last_live;
    struct process_s *next;
} process_t;

typedef struct args_s {
    int dump;
    int nb_players;
    char *files[4];
    int numbers[4];
    int addresses[4];
} args_t;

typedef struct vm_s {
    unsigned char memory[MEM_SIZE];
    player_t players[4];
    process_t *processes;
    int nb_players;
    int cycle;
    int cycle_to_die;
    int nbr_live;
    int dump;
} vm_t;

int my_strcmp(char const *s1, char const *s2);
void init_args(args_t *args);
void parse_args(int argc, char **argv, args_t *args);
int my_atoi(char *str);
int load_champion(char *file, unsigned char *memory, int address,
    player_t *player);
void set_address(args_t *args);
process_t *create_process(int player_number, int pc);
void add_process(process_t **processes, process_t *new);
void execute_process(vm_t *vm, process_t *process);
int swap_int(int n);
void dump_vm(vm_t *vm);
char *my_strcpy(char *dest, char const *src);
char *get_player_type(vm_t *vm, int player_number);
int my_strlen(char const *str);
void run_vm(vm_t *vm);
void skip_instruction(vm_t *vm, process_t *process, int op);
void op_zjmp(vm_t *vm, process_t *process);
int swap_int(int n);
void op_ld(vm_t *vm, process_t *process);

#endif /* COREWAR_H */
