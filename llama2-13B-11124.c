//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

typedef struct {
    int x;
    int y;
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
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            int aliveNeighbors = 0;

            // Count the number of alive neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) continue;
                    if (grid->cells[i + k][j + l].x < 0 || grid->cells[i + k][j + l].x >= GRID_SIZE ||
                            grid->cells[i + k][j + l].y < 0 || grid->cells[i + k][j + l].y >= GRID_SIZE) {
                        continue;
                    }
                    if (grid->cells[i + k][j + l].x == grid->cells[i][j].x && grid->cells[i + k][j + l].y == grid->cells[i][j].y) {
                        aliveNeighbors++;
                    }
                }
            }

            // Apply the rules
            if (grid->cells[i][j].x == 0) {
                // Dead cell becomes alive if it has 3 alive neighbors
                if (aliveNeighbors >= 3) {
                    grid->cells[i][j].x = 1;
                }
            } else if (grid->cells[i][j].x == 1) {
                // Alive cell dies if it has fewer than 2 alive neighbors
                if (aliveNeighbors < 2) {
                    grid->cells[i][j].x = 0;
                }
            }
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;

    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (grid->cells[i][j].x == 1) {
                printf("X");
            } else {
                printf(".");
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
        sleep(1);
    }

    return 0;
}