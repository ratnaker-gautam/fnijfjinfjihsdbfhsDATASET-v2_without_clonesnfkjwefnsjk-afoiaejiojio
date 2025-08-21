//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define GRID_SIZE (CELL_WIDTH * CELL_HEIGHT)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[GRID_SIZE];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid->cells[i * GRID_SIZE + j].x = i % CELL_WIDTH;
            grid->cells[i * GRID_SIZE + j].y = j % CELL_HEIGHT;
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            int neighbors = 0;
            if (i - 1 >= 0 && grid->cells[i - 1 * GRID_SIZE + j].x == grid->cells[i * GRID_SIZE + j].x) {
                neighbors++;
            }
            if (i + 1 < GRID_SIZE && grid->cells[i + 1 * GRID_SIZE + j].x == grid->cells[i * GRID_SIZE + j].x) {
                neighbors++;
            }
            if (j - 1 >= 0 && grid->cells[i * GRID_SIZE + j - 1].x == grid->cells[i * GRID_SIZE + j].x) {
                neighbors++;
            }
            if (j + 1 < GRID_SIZE && grid->cells[i * GRID_SIZE + j + 1].x == grid->cells[i * GRID_SIZE + j].x) {
                neighbors++;
            }
            grid->cells[i * GRID_SIZE + j].x += neighbors * (grid->cells[i * GRID_SIZE + j].x > neighbors ? -1 : 1);
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            printf(" %d", grid->cells[i * GRID_SIZE + j].x);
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