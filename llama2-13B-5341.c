//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CELLS 100
#define CELL_SIZE 10

struct Cell {
    int alive;
    int neighbors[MAX_CELLS];
};

struct Grid {
    struct Cell cells[MAX_CELLS][MAX_CELLS];
    int width, height;
};

void init_grid(struct Grid *grid, int width, int height) {
    int i, j;

    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            grid->cells[i][j].alive = (rand() % 2) ? 1 : 0;
            grid->cells[i][j].neighbors[i] = 0;
            for (int k = -1; k <= 1; k++) {
                if (i + k >= 0 && i + k < width && j + k >= 0 && j + k < height) {
                    grid->cells[i][j].neighbors[k] = grid->cells[i + k][j + k].alive;
                }
            }
        }
    }
}

void update_grid(struct Grid *grid) {
    int i, j, k;

    for (i = 0; i < grid->width; i++) {
        for (j = 0; j < grid->height; j++) {
            int alive_neighbors = 0;
            for (k = -1; k <= 1; k++) {
                if (i + k >= 0 && i + k < grid->width && j + k >= 0 && j + k < grid->height) {
                    alive_neighbors += grid->cells[i + k][j + k].alive;
                }
            }
            grid->cells[i][j].alive = (grid->cells[i][j].alive && alive_neighbors >= 2) ? 1 : 0;
        }
    }
}

void draw_grid(struct Grid *grid) {
    int i, j;

    for (i = 0; i < grid->width; i++) {
        for (j = 0; j < grid->height; j++) {
            if (grid->cells[i][j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    struct Grid grid;
    int width, height;

    width = 10;
    height = 10;

    init_grid(&grid, width, height);

    for (int i = 0; i < 100; i++) {
        update_grid(&grid);
        draw_grid(&grid);
    }

    return 0;
}