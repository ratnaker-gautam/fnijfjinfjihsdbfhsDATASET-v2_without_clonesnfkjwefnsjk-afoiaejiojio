//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define GENERATIONS 100

typedef struct {
    int x;
    int y;
    int alive;
} cell_t;

cell_t grid[CELL_WIDTH * CELL_HEIGHT];

void init_grid() {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            grid[i * CELL_HEIGHT + j].x = i;
            grid[i * CELL_HEIGHT + j].y = j;
            grid[i * CELL_HEIGHT + j].alive = (i + j) % 2 == 0;
        }
    }
}

void update_grid() {
    int i, j, alive_neighbors = 0;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid[i * CELL_HEIGHT + j].alive) {
                alive_neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k == 0 || l == 0) {
                            continue;
                        }
                        if (grid[i * CELL_HEIGHT + j + k].alive &&
                            grid[i * CELL_HEIGHT + j + l].alive) {
                            alive_neighbors++;
                        }
                    }
                }
                if (alive_neighbors >= 2 && alive_neighbors <= 3) {
                    grid[i * CELL_HEIGHT + j].alive = 1 - grid[i * CELL_HEIGHT + j].alive;
                } else {
                    grid[i * CELL_HEIGHT + j].alive = 0;
                }
            }
        }
    }
}

void draw_grid() {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid[i * CELL_HEIGHT + j].alive) {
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
    init_grid();

    for (int i = 0; i < GENERATIONS; i++) {
        update_grid();
        draw_grid();
        printf("Generation %d\n", i + 1);
    }

    return 0;
}