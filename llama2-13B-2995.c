//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

typedef struct cell {
    int alive;
} cell_t;

typedef struct grid {
    cell_t cells[GRID_SIZE][CELL_SIZE];
} grid_t;

void init_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            grid->cells[i][j].alive = (rand() % 2) == 0;
        }
    }
}

void update_grid(grid_t *grid) {
    int i, j, next_alive = 0;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (grid->cells[i][j].alive) {
                if (((i == 0) || (i == GRID_SIZE - 1)) &&
                        ((j == 0) || (j == CELL_SIZE - 1))) {
                    // check if cell is on the border and alive, if so, increment next_alive
                    next_alive++;
                }
                if (grid->cells[i][j].alive && grid->cells[i][j].alive == grid->cells[i][j + 1].alive) {
                    // check if cell is part of a alive group, if so, increment next_alive
                    next_alive++;
                }
            }
        }
    }

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (grid->cells[i][j].alive) {
                grid->cells[i][j].alive = next_alive > 0;
                next_alive--;
            }
        }
    }
}

void display_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (grid->cells[i][j].alive) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int main() {
    grid_t grid;

    srand(time(NULL));

    init_grid(&grid);

    for (int i = 0; i < 100; i++) {
        update_grid(&grid);
        display_grid(&grid);
    }

    return 0;
}