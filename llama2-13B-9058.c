//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 10)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cell[WINDOW_WIDTH][WINDOW_HEIGHT];
} Grid;

void initGrid(Grid *grid) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            grid->cell[i][j].x = i % 2 == 0 ? 1 : 0;
            grid->cell[i][j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (grid->cell[i][j].x && grid->cell[i][j].y) {
                grid->cell[i][j].x = grid->cell[i][j].x * 2;
            } else if (!grid->cell[i][j].x && !grid->cell[i][j].y) {
                grid->cell[i][j].x = 1;
            } else {
                grid->cell[i][j].x = 0;
            }
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (grid->cell[i][j].x == 1) {
                printf("X ");
            } else if (grid->cell[i][j].y == 1) {
                printf("Y ");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    Grid grid;

    initGrid(&grid);

    for (int i = 0; i < 10; i++) {
        updateGrid(&grid);
        drawGrid(&grid);
    }

    return 0;
}