//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cell[CELL_WIDTH][CELL_HEIGHT];
} Grid;

void init_grid(Grid *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            grid->cell[i][j].x = i * CELL_WIDTH / 10;
            grid->cell[i][j].y = j * CELL_HEIGHT / 10;
        }
    }
}

void draw_grid(Grid *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            printf("{%d, %d} ", grid->cell[i][j].x, grid->cell[i][j].y);
        }
        printf("\n");
    }
}

void update_grid(Grid *grid) {
    int i, j;

    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cell[i][j].x > CELL_WIDTH / 2) {
                grid->cell[i][j].x -= 1;
            } else if (grid->cell[i][j].x < CELL_WIDTH / 2) {
                grid->cell[i][j].x += 1;
            }

            if (grid->cell[i][j].y > CELL_HEIGHT / 2) {
                grid->cell[i][j].y -= 1;
            } else if (grid->cell[i][j].y < CELL_HEIGHT / 2) {
                grid->cell[i][j].y += 1;
            }
        }
    }
}

int main() {
    Grid grid;

    init_grid(&grid);

    draw_grid(&grid);

    update_grid(&grid);

    draw_grid(&grid);

    return 0;
}