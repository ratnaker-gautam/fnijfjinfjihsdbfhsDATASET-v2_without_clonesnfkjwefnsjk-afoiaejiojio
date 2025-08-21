//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[CELL_WIDTH][CELL_HEIGHT];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            grid->cells[i][j].x = i * CELL_WIDTH / 10;
            grid->cells[i][j].y = j * CELL_HEIGHT / 10;
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            printf("{%d, %d}", grid->cells[i][j].x, grid->cells[i][j].y);
            if (grid->cells[i][j].x >= 5 && grid->cells[i][j].x <= 8 &&
                    grid->cells[i][j].y >= 5 && grid->cells[i][j].y <= 8) {
                printf("*");
            }
            printf("\n");
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j, nextState;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            nextState = grid->cells[i][j].x + grid->cells[i][j].y;
            if (nextState > 10) {
                nextState = 0;
            }
            grid->cells[i][j].x = nextState;
        }
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);
    drawGrid(&grid);
    updateGrid(&grid);
    drawGrid(&grid);
    return 0;
}