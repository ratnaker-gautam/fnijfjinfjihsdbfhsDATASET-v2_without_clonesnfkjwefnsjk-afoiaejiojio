//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GRID_SIZE 100

typedef struct {
    int grid[MAX_GRID_SIZE][MAX_GRID_SIZE];
    int num_blocks;
} PercolationGrid;

void init_grid(PercolationGrid* grid) {
    for (int i = 0; i < MAX_GRID_SIZE; i++) {
        for (int j = 0; j < MAX_GRID_SIZE; j++) {
            grid->grid[i][j] = 0;
        }
    }
    grid->num_blocks = 0;
}

void add_block(PercolationGrid* grid, int x, int y) {
    grid->grid[x][y] = 1;
    grid->num_blocks++;
}

void remove_block(PercolationGrid* grid, int x, int y) {
    grid->grid[x][y] = 0;
    grid->num_blocks--;
}

int is_percolated(PercolationGrid* grid) {
    for (int i = 0; i < MAX_GRID_SIZE; i++) {
        if (grid->grid[i][0] == 1) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    PercolationGrid grid;
    init_grid(&grid);

    int x, y;
    while (grid.num_blocks < 50) {
        x = rand() % MAX_GRID_SIZE;
        y = rand() % MAX_GRID_SIZE;
        add_block(&grid, x, y);
    }

    while (1) {
        if (is_percolated(&grid)) {
            printf("The grid is percolated!\n");
            break;
        }
        x = rand() % MAX_GRID_SIZE;
        y = rand() % MAX_GRID_SIZE;
        remove_block(&grid, x, y);
    }

    return 0;
}