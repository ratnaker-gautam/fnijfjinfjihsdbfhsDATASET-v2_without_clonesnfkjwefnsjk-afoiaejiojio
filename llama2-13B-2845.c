//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define CELL_SIZE 10
#define GRID_SIZE 100
#define GENERATIONS 100

typedef struct cell {
    int alive;
    int born;
} cell_t;

typedef struct grid {
    cell_t cells[GRID_SIZE][GRID_SIZE];
} grid_t;

void init_grid(grid_t *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid->cells[i][j].alive = rand() % 2;
            grid->cells[i][j].born = 0;
        }
    }
}

void update_grid(grid_t *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (grid->cells[i][j].alive && grid->cells[i][j].born < 2) {
                grid->cells[i][j].born++;
            }
            if (!grid->cells[i][j].alive && grid->cells[i][j].born > 0) {
                grid->cells[i][j].alive = 1;
            }
            if (grid->cells[i][j].alive && grid->cells[i][j].born == 2) {
                grid->cells[i][j].alive = 0;
            }
        }
    }
}

void draw_grid(grid_t *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (grid->cells[i][j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    grid_t grid;
    init_grid(&grid);

    for (int i = 0; i < GENERATIONS; i++) {
        update_grid(&grid);
        draw_grid(&grid);
        printf("Generation %d\n", i + 1);
        sleep(1);
    }

    return 0;
}