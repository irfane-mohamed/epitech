/*
** EPITECH PROJECT, 2026
** header.c
** File description:
** header.c
*/

#include "corewar.h"
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <stdio.h>

int swap_int(int n)
{
    return (((n >> 24) & 0xFF) |
        ((n >> 8) & 0xFF00) |
        ((n << 8) & 0xFF0000) |
        ((n << 24) & 0xFF000000));
}

static int read_header(int fd, header_t *header)
{
    if (read(fd, header, sizeof(header_t)) != sizeof(header_t))
        return 0;
    header->magic = swap_int(header->magic);
    header->prog_size = swap_int(header->prog_size);
    if (header->magic != COREWAR_EXEC_MAGIC)
        return 0;
    return 1;
}

static int read_code(int fd, unsigned char *memory, int address,
    header_t *header)
{
    if (read(fd, memory + address, header->prog_size) != header->prog_size)
        return 0;
    return 1;
}

int load_champion(char *file, unsigned char *memory, int address,
    player_t *player)
{
    header_t header = {0};
    int fd = open(file, O_RDONLY);

    if (fd < 0)
        return 0;
    if (!read_header(fd, &header)) {
        close(fd);
        return 0;
    }
    if (!read_code(fd, memory, address, &header)) {
        close(fd);
        return 0;
    }
    my_strcpy(player->name, header.prog_name);
    close(fd);
    return 1;
}
