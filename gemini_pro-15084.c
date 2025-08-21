//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE     100
#define ITERATIONS    100
#define NEIGHBORS     8

struct cell {
    int state;
};

struct grid {
    struct cell cells[GRID_SIZE][GRID_SIZE];
    int generation;
};

void init_grid(struct grid *g) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            g->cells[i][j].state = rand() % 2;
        }
    }
    g->generation = 0;
}

void print_grid(struct grid *g) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            printf("%c", g->cells[i][j].state ? '#' : '.');
        }
        printf("\n");
    }
}

int count_neighbors(struct grid *g, int row, int col) {
    int i, j, count = 0;

    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }

            if (row + i >= 0 && row + i < GRID_SIZE &&
                col + j >= 0 && col + j < GRID_SIZE &&
                g->cells[row + i][col + j].state) {

                count++;
            }
        }
    }

    return count;
}

void update_grid(struct grid *g) {
    int i, j;
    struct grid ngrid;

    ngrid = *g;
    ngrid.generation = g->generation + 1;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            int neighbors = count_neighbors(g, i, j);

            if (g->cells[i][j].state) {
                if (neighbors < 2 || neighbors > 3) {
                    ngrid.cells[i][j].state = 0;
                }
            } else {
                if (neighbors == 3) {
                    ngrid.cells[i][j].state = 1;
                }
            }
        }
    }

    *g = ngrid;
}

int main() {
    struct grid grid;
    int i;

    srand(time(NULL));

    init_grid(&grid);

    for (i = 0; i < ITERATIONS; i++) {
        printf("Generation %d\n", grid.generation);
        print_grid(&grid);
        update_grid(&grid);
    }

    return 0;
}