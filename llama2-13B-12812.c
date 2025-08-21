//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CELL_WIDTH  10
#define CELL_HEIGHT 10
#define GRID_SIZE   (CELL_WIDTH * CELL_HEIGHT)

typedef struct cell {
    int x;
    int y;
    int alive;
} cell_t;

cell_t cells[GRID_SIZE];

void init_grid(void) {
    int i, j;

    for (i = 0; i < CELL_HEIGHT; i++) {
        for (j = 0; j < CELL_WIDTH; j++) {
            cells[i * CELL_WIDTH + j].x = j;
            cells[i * CELL_WIDTH + j].y = i;
            cells[i * CELL_WIDTH + j].alive = (rand() % 2) ? 1 : 0;
        }
    }
}

void draw_grid(void) {
    int i, j;

    for (i = 0; i < CELL_HEIGHT; i++) {
        for (j = 0; j < CELL_WIDTH; j++) {
            if (cells[i * CELL_WIDTH + j].alive) {
                printf("O ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void update_grid(void) {
    int i, j, next_alive;

    for (i = 0; i < CELL_HEIGHT; i++) {
        for (j = 0; j < CELL_WIDTH; j++) {
            next_alive = 0;

            if (cells[i * CELL_WIDTH + j].alive) {
                if (j + 1 < CELL_WIDTH && cells[i * CELL_WIDTH + j + 1].alive) {
                    next_alive |= 2;
                }
                if (i + 1 < CELL_HEIGHT && cells[i * CELL_WIDTH + j + CELL_WIDTH].alive) {
                    next_alive |= 4;
                }
            }

            cells[i * CELL_WIDTH + j].alive = next_alive;
        }
    }
}

int main(void) {
    init_grid();

    for (int gen = 0; gen < 10; gen++) {
        update_grid();
        draw_grid();
        printf("Generation %d\n", gen);
    }

    return 0;
}