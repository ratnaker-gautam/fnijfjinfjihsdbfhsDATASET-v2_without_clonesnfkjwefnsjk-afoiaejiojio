//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define CELL_SIZE 10
#define WINDOW_SIZE (CELL_SIZE * 10)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[WINDOW_SIZE][WINDOW_SIZE];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_SIZE; i++) {
        for (j = 0; j < WINDOW_SIZE; j++) {
            grid->cells[i][j].x = i % 2 == 0 ? 10 : -10;
            grid->cells[i][j].y = j % 2 == 0 ? 10 : -10;
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_SIZE; i++) {
        for (j = 0; j < WINDOW_SIZE; j++) {
            int neighbors = 0;
            if (i - 1 >= 0 && grid->cells[i - 1][j].x == grid->cells[i][j].x) neighbors++;
            if (i + 1 < WINDOW_SIZE && grid->cells[i + 1][j].x == grid->cells[i][j].x) neighbors++;
            if (j - 1 >= 0 && grid->cells[i][j - 1].x == grid->cells[i][j].x) neighbors++;
            if (j + 1 < WINDOW_SIZE && grid->cells[i][j + 1].x == grid->cells[i][j].x) neighbors++;

            if (neighbors < 2 || neighbors > 3) {
                grid->cells[i][j].x = 0;
            } else {
                grid->cells[i][j].x = grid->cells[i][j].x + (grid->cells[i][j].x > 0 ? 1 : -1);
            }
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_SIZE; i++) {
        for (j = 0; j < WINDOW_SIZE; j++) {
            printf("{%d, %d} ", grid->cells[i][j].x, grid->cells[i][j].y);
        }
        printf("\n");
    }
}

int main() {
    Grid grid;
    initGrid(&grid);

    for (int i = 0; i < 100; i++) {
        updateGrid(&grid);
        drawGrid(&grid);
    }

    return 0;
}