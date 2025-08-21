//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRID_SIZE 100
#define CELL_SIZE 10

typedef struct {
    int x;
    int y;
    int state;
} Cell;

Cell grid[GRID_SIZE][GRID_SIZE];

void initGrid(void) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid[i][j].x = i * CELL_SIZE;
            grid[i][j].y = j * CELL_SIZE;
            grid[i][j].state = (i + j) % 2 ? 1 : 0; // initialize cells with a random state
        }
    }
}

void updateGrid(void) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            int neighbors = 0;
            if (i - 1 >= 0 && grid[i - 1][j].state == 1) neighbors++;
            if (i + 1 < GRID_SIZE && grid[i + 1][j].state == 1) neighbors++;
            if (j - 1 >= 0 && grid[i][j - 1].state == 1) neighbors++;
            if (j + 1 < GRID_SIZE && grid[i][j + 1].state == 1) neighbors++;
            if (neighbors == 2 || neighbors == 3) {
                grid[i][j].state = 1 - grid[i][j].state; // alive cell becomes dead if all neighbors are alive, or if exactly 2 or 3 neighbors are alive
            } else if (neighbors == 0) {
                grid[i][j].state = 0; // dead cell stays dead if no neighbors are alive
            }
        }
    }
}

void drawGrid(void) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].state == 1) {
                printf("O"); // draw alive cell as 'O'
            } else {
                printf("."); // draw dead cell as '.'
            }
        }
        printf("\n");
    }
}

int main(void) {
    initGrid();
    for (int gen = 0; gen < 100; gen++) {
        updateGrid();
        drawGrid();
    }
    return 0;
}