//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define GRID_SIZE (CELL_WIDTH * CELL_HEIGHT)

typedef struct cell {
    int alive;
} cell_t;

typedef struct grid {
    cell_t cells[GRID_SIZE];
} grid_t;

void init_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            grid->cells[i * CELL_HEIGHT + j].alive = (i % 2 == 0) && (j % 2 == 0);
        }
    }
}

void draw_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cells[i * CELL_HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

void update_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cells[i * CELL_HEIGHT + j].alive) {
                if (i + j == 2 || i - j == 2 || i == j + 1 || i == j - 1) {
                    grid->cells[i * CELL_HEIGHT + j].alive = 0;
                } else {
                    grid->cells[i * CELL_HEIGHT + j].alive = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    grid_t grid;
    init_grid(&grid);

    while (1) {
        update_grid(&grid);
        draw_grid(&grid);
        printf("Press Enter to continue...\n");
        getchar();
    }

    return 0;
}