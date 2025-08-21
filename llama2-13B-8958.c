//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

typedef struct {
    int x;
    int y;
    int state;
} Cell;

typedef struct {
    Cell cells[GRID_SIZE][CELL_SIZE];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            grid->cells[i][j].x = i * CELL_SIZE + j;
            grid->cells[i][j].y = i;
            grid->cells[i][j].state = (i + j) % 2 ? 1 : 0;
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j, nextState;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            nextState = grid->cells[i][j].state;
            if (nextState == 1) {
                if (grid->cells[i][j].x + grid->cells[i][j].y == 2 * CELL_SIZE) {
                    nextState = 0;
                } else if (grid->cells[i][j].x - grid->cells[i][j].y == 2 * CELL_SIZE) {
                    nextState = 1;
                }
            }
            grid->cells[i][j].state = nextState;
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (grid->cells[i][j].state == 1) {
                printf("O ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);
    for (int i = 0; i < 100; i++) {
        updateGrid(&grid);
        drawGrid(&grid);
    }
    return 0;
}