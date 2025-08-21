//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CELL_SIZE 10
#define WINDOW_SIZE (CELL_SIZE * 10)

typedef struct {
    char alive;
    char next_alive;
} cell_t;

typedef struct {
    cell_t cells[WINDOW_SIZE];
} grid_t;

void init_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < WINDOW_SIZE; i++) {
        for (j = 0; j < WINDOW_SIZE; j++) {
            grid->cells[i * WINDOW_SIZE + j].alive = (i % 2) == 0;
            grid->cells[i * WINDOW_SIZE + j].next_alive = grid->cells[i * WINDOW_SIZE + j].alive;
        }
    }
}

void apply_rule(grid_t *grid) {
    int i, j;

    for (i = 0; i < WINDOW_SIZE; i++) {
        for (j = 0; j < WINDOW_SIZE; j++) {
            if (grid->cells[i * WINDOW_SIZE + j].next_alive != grid->cells[i * WINDOW_SIZE + j].alive) {
                grid->cells[i * WINDOW_SIZE + j].next_alive = !grid->cells[i * WINDOW_SIZE + j].alive;
            }
        }
    }
}

void draw_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < WINDOW_SIZE; i++) {
        for (j = 0; j < WINDOW_SIZE; j++) {
            if (grid->cells[i * WINDOW_SIZE + j].alive) {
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

    init_grid(&grid);

    for (int i = 0; i < 100; i++) {
        apply_rule(&grid);
        draw_grid(&grid);
    }

    return 0;
}