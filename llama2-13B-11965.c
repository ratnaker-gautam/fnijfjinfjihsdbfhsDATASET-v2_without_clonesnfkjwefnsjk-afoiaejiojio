//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define GENERATIONS 100

typedef struct {
    char alive;
} cell_t;

typedef struct {
    cell_t cells[CELL_WIDTH][CELL_HEIGHT];
} grid_t;

void init_grid(grid_t *grid) {
    int i, j;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            grid->cells[i][j].alive = (i % 2 == 0 && j % 2 == 0) ? 1 : 0;
        }
    }
}

void update_grid(grid_t *grid) {
    int i, j, next_alive = 0;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cells[i][j].alive) {
                next_alive |= (i % 2 == 0 && j % 2 == 0) ? 1 : 0;
            }
        }
    }
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cells[i][j].alive) {
                if (next_alive & (1 << (i * CELL_HEIGHT + j))) {
                    grid->cells[i][j].alive = 1;
                } else {
                    grid->cells[i][j].alive = 0;
                }
            }
        }
    }
}

void print_grid(grid_t *grid) {
    int i, j;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cells[i][j].alive) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

int main() {
    grid_t grid;
    init_grid(&grid);

    for (int i = 0; i < GENERATIONS; i++) {
        update_grid(&grid);
        print_grid(&grid);
    }

    return 0;
}