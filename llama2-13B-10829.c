//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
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
            grid[i][j].state = (rand() % 2) - 1;
        }
    }
}

void updateGrid(void) {
    int i, j, nextState;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            nextState = 0;

            if (grid[i][j].state == 1) {
                if (grid[i][j].x + 1 < GRID_SIZE && grid[i][j].state == 1) {
                    nextState = grid[i][j].state;
                } else if (grid[i][j].x - 1 >= 0 && grid[i][j].state == 1) {
                    nextState = grid[i][j].state;
                } else if (grid[i][j].y + 1 < GRID_SIZE && grid[i][j].state == 1) {
                    nextState = grid[i][j].state;
                } else if (grid[i][j].y - 1 >= 0 && grid[i][j].state == 1) {
                    nextState = grid[i][j].state;
                }
            }

            grid[i][j].state = nextState;
        }
    }
}

void drawGrid(void) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j].state);
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    initGrid();

    for (int i = 0; i < 100; i++) {
        updateGrid();
        drawGrid();
    }

    return 0;
}