//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

typedef struct cell {
    int x;
    int y;
    int alive;
} cell_t;

cell_t cells[GRID_SIZE][CELL_SIZE];

void init_grid() {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            cells[i][j].x = i * CELL_SIZE + j;
            cells[i][j].y = i;
            cells[i][j].alive = (rand() % 2) ? 1 : 0;
        }
    }
}

void draw_grid() {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (cells[i][j].alive) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void update_grid() {
    int i, j, next_alive;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            next_alive = 0;

            if (cells[i][j].alive) {
                if (i + j == GRID_SIZE - 1) {
                    next_alive = 1;
                } else if (i - j == 0) {
                    next_alive = 1;
                } else if (i + j - 1 == GRID_SIZE - 1) {
                    next_alive = 1;
                } else if (i - j + 1 == 0) {
                    next_alive = 1;
                }
            }

            cells[i][j].alive = next_alive;
        }
    }
}

int main() {
    srand(time(NULL));

    init_grid();
    draw_grid();

    for (int i = 0; i < 100; i++) {
        update_grid();
        draw_grid();
    }

    return 0;
}