//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

typedef struct cell {
    int alive;
} cell_t;

typedef struct grid {
    cell_t cells[GRID_SIZE][GRID_SIZE];
} grid_t;

void create_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid->cells[i][j].alive = (i + j) % 2 == 0;
        }
    }
}

void update_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (grid->cells[i][j].alive) {
                if (is_alive_neighbor(grid, i, j)) {
                    grid->cells[i][j].alive = 1;
                } else {
                    grid->cells[i][j].alive = 0;
                }
            }
        }
    }
}

int is_alive_neighbor(grid_t *grid, int i, int j) {
    int count = 0;

    for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
            if (k == 0 || l == 0 || i + k < 0 || i + k >= GRID_SIZE ||
                    j + l < 0 || j + l >= GRID_SIZE) {
                continue;
            }

            if (grid->cells[i + k][j + l].alive) {
                count++;
            }
        }
    }

    return count == 2 || count == 3;
}

void print_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (grid->cells[i][j].alive) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    grid_t grid;

    create_grid(&grid);
    update_grid(&grid);
    print_grid(&grid);

    return 0;
}