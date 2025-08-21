//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_WIDTH (80 / CELL_SIZE)
#define GRID_HEIGHT (60 / CELL_SIZE)

typedef struct {
    int x;
    int y;
    int alive;
} Cell;

typedef struct {
    Cell cells[GRID_WIDTH][GRID_HEIGHT];
} Grid;

void init_grid(Grid *grid) {
    int i, j;
    for (i = 0; i < GRID_WIDTH; i++) {
        for (j = 0; j < GRID_HEIGHT; j++) {
            grid->cells[i][j].x = i * CELL_SIZE;
            grid->cells[i][j].y = j * CELL_SIZE;
            grid->cells[i][j].alive = rand() % 2;
        }
    }
}

void update_grid(Grid *grid) {
    int i, j;
    for (i = 0; i < GRID_WIDTH; i++) {
        for (j = 0; j < GRID_HEIGHT; j++) {
            int neighbors = 0;
            if (i - 1 >= 0 && grid->cells[i - 1][j].alive) {
                neighbors++;
            }
            if (i + 1 < GRID_WIDTH && grid->cells[i + 1][j].alive) {
                neighbors++;
            }
            if (j - 1 >= 0 && grid->cells[i][j - 1].alive) {
                neighbors++;
            }
            if (j + 1 < GRID_HEIGHT && grid->cells[i][j + 1].alive) {
                neighbors++;
            }
            if (neighbors == 2 || neighbors == 3) {
                grid->cells[i][j].alive = 1 - grid->cells[i][j].alive;
            } else if (neighbors == 0) {
                grid->cells[i][j].alive = 0;
            }
        }
    }
}

void draw_grid(Grid *grid) {
    int i, j;
    for (i = 0; i < GRID_WIDTH; i++) {
        for (j = 0; j < GRID_HEIGHT; j++) {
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
    Grid grid;
    init_grid(&grid);

    while (1) {
        update_grid(&grid);
        draw_grid(&grid);
        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}