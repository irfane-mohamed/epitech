/*
** EPITECH PROJECT, 2026
** grid.c
** File description:
** grid.c
*/

#include <stdlib.h>

static int *allow_row(int size)
{
    int *row = malloc(sizeof(int) * size);
    int i = 0;

    if (row == NULL)
        return (NULL);
    for (i = 0; i < size; i += 1)
        row[i] = 1;
    return row;
}

int **create_grid(int size)
{
    int **grid = malloc(sizeof(int *) * size);
    int i = 0;

    if (grid == NULL)
        return (NULL);
    for (i = 0; i < size; i += 1) {
        grid[i] = allow_row(size);
        if (grid[i] == NULL)
            return (NULL);
    }
    return (grid);
}

void init_cells(int **grid, int size)
{
    for (int i = 1; i < size; i += 2) {
        for (int j = 1; j < size; j += 2) {
            grid[i][j] = 0;
        }
    }
}