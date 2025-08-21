//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

typedef struct {
    int alive;
} cell_t;

typedef struct {
    cell_t cells[GRID_SIZE][CELL_SIZE];
} grid_t;

void init_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            grid->cells[i][j].alive = rand() % 2;
        }
    }
}

void update_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (grid->cells[i][j].alive) {
                if (i == GRID_SIZE - 1 && j == CELL_SIZE - 1) {
                    // If the cell is alive and at the bottom-right corner,
                    // it stays alive in the next generation.
                    grid->cells[i][j].alive = 1;
                } else if (i == 0 || j == 0 || i == GRID_SIZE - 1 || j == CELL_SIZE - 1) {
                    // If the cell is alive and at the boundary,
                    // it dies due to lack of neighbors.
                    grid->cells[i][j].alive = 0;
                } else {
                    // If the cell is alive and has alive neighbors,
                    // it stays alive in the next generation.
                    grid->cells[i][j].alive = 1;
                }
            } else {
                // If the cell is dead and has alive neighbors,
                // it becomes alive in the next generation.
                grid->cells[i][j].alive = 1;
            }
        }
    }
}

void draw_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (grid->cells[i][j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    grid_t grid;
    init_grid(&grid);

    for (int i = 0; i < 100; i++) {
        update_grid(&grid);
        draw_grid(&grid);
    }

    return 0;
}