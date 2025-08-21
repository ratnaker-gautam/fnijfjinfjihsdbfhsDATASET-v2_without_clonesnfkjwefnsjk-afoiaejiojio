//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 2)
#define WINDOW_HEIGHT (CELL_SIZE * 2)

typedef struct cell {
    int alive;
    int next_alive;
} cell_t;

cell_t cells[WINDOW_WIDTH * WINDOW_HEIGHT];

void init_cells(void) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            cells[i * WINDOW_HEIGHT + j].alive = (i % 2) == 0;
            cells[i * WINDOW_HEIGHT + j].next_alive = cells[i * WINDOW_HEIGHT + j].alive;
        }
    }
}

void update_cells(void) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i * WINDOW_HEIGHT + j].next_alive == 1) {
                cells[i * WINDOW_HEIGHT + j].alive = 1;
            } else if (cells[i * WINDOW_HEIGHT + j].next_alive == 0) {
                cells[i * WINDOW_HEIGHT + j].alive = 0;
            }
        }
    }
}

void draw_cells(void) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i * WINDOW_HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int main(void) {
    init_cells();

    for (int i = 0; i < 100; i++) {
        update_cells();
        draw_cells();
    }

    return 0;
}