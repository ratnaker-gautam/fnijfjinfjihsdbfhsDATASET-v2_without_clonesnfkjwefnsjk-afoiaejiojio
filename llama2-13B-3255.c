//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 2)
#define WINDOW_HEIGHT (CELL_SIZE * 2)

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[WINDOW_WIDTH][WINDOW_HEIGHT];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            grid->cells[i][j].x = i % 2 == 0 ? 1 : 0;
            grid->cells[i][j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (grid->cells[i][j].x == 1 && grid->cells[i][j].y == 1) {
                // If the cell is alive and has two alive neighbors, leave it alive
                if (isAlive(grid, i, j - 1) && isAlive(grid, i, j + 1) &&
                        isAlive(grid, i - 1, j) && isAlive(grid, i + 1, j)) {
                    grid->cells[i][j].x = 1;
                } else {
                    // If the cell is alive but has fewer than two alive neighbors, die
                    if (isAlive(grid, i, j - 1) || isAlive(grid, i, j + 1) ||
                            isAlive(grid, i - 1, j) || isAlive(grid, i + 1, j)) {
                        grid->cells[i][j].x = 0;
                    }
                }
            } else if (grid->cells[i][j].x == 0 && grid->cells[i][j].y == 1) {
                // If the cell is dead and has three alive neighbors, come to life
                if (isAlive(grid, i, j - 1) && isAlive(grid, i, j + 1) &&
                        isAlive(grid, i - 1, j) && isAlive(grid, i + 1, j)) {
                    grid->cells[i][j].x = 1;
                }
            }
        }
    }
}

int isAlive(Grid *grid, int x, int y) {
    return grid->cells[x][y].x == 1;
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (grid->cells[i][j].x == 1) {
                printf("O ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);

    for (int i = 0; i < 1000; i++) {
        updateGrid(&grid);
        drawGrid(&grid);
        printf("Generation %d\n", i + 1);
    }

    return 0;
}