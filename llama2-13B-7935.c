//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 10)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[WINDOW_WIDTH * WINDOW_HEIGHT];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            grid->cells[i * WINDOW_HEIGHT + j].x = rand() % CELL_SIZE;
            grid->cells[i * WINDOW_HEIGHT + j].y = rand() % CELL_SIZE;
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            int aliveNeighbors = 0;
            if (i - 1 >= 0 && grid->cells[i - 1 * WINDOW_HEIGHT + j].x == grid->cells[i * WINDOW_HEIGHT + j].x) {
                aliveNeighbors++;
            }
            if (i + 1 < WINDOW_WIDTH && grid->cells[i + 1 * WINDOW_HEIGHT + j].x == grid->cells[i * WINDOW_HEIGHT + j].x) {
                aliveNeighbors++;
            }
            if (j - 1 >= 0 && grid->cells[i * WINDOW_HEIGHT + j - 1].x == grid->cells[i * WINDOW_HEIGHT + j].x) {
                aliveNeighbors++;
            }
            if (j + 1 < WINDOW_HEIGHT && grid->cells[i * WINDOW_HEIGHT + j + 1].x == grid->cells[i * WINDOW_HEIGHT + j].x) {
                aliveNeighbors++;
            }
            if (aliveNeighbors < 2 || aliveNeighbors > 3) {
                grid->cells[i * WINDOW_HEIGHT + j].x = 0;
            } else {
                grid->cells[i * WINDOW_HEIGHT + j].x = 1;
            }
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (grid->cells[i * WINDOW_HEIGHT + j].x == 1) {
                printf("X ");
            } else {
                printf("O ");
            }
        }
        printf("\n");
    }
}

int main() {
    Grid grid;
    initGrid(&grid);
    updateGrid(&grid);
    drawGrid(&grid);
    return 0;
}