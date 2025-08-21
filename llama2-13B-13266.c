//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define GRID_SIZE (CELL_WIDTH * CELL_HEIGHT)

typedef struct cell {
    int alive;
} cell_t;

cell_t cells[GRID_SIZE];
int generation = 0;

void init_grid() {
    int i, j;

    for (i = 0; i < CELL_HEIGHT; i++) {
        for (j = 0; j < CELL_WIDTH; j++) {
            cells[i * CELL_WIDTH + j].alive = (i + j) % 2 == 0;
        }
    }
}

void update_grid() {
    int i, j, alive_neighbors = 0;

    for (i = 0; i < CELL_HEIGHT; i++) {
        for (j = 0; j < CELL_WIDTH; j++) {
            if (cells[i * CELL_WIDTH + j].alive) {
                alive_neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k == 0 || l == 0 || cells[i * CELL_WIDTH + j + k].alive || cells[i * CELL_WIDTH + j + l].alive) {
                            continue;
                        }
                        alive_neighbors++;
                    }
                }
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    cells[i * CELL_WIDTH + j].alive = 0;
                }
            }
        }
    }
}

void draw_grid() {
    int i, j;

    for (i = 0; i < CELL_HEIGHT; i++) {
        for (j = 0; j < CELL_WIDTH; j++) {
            if (cells[i * CELL_WIDTH + j].alive) {
                printf("O ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

int main() {
    init_grid();
    for (int i = 0; i < 100; i++) {
        update_grid();
        draw_grid();
    }
    return 0;
}