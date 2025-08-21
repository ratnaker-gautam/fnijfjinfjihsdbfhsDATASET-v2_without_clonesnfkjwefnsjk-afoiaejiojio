//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define CELL_SIZE 10
#define GRID_SIZE 100
#define GENERATIONS 100

typedef struct {
    int x;
    int y;
} Cell;

typedef struct {
    Cell cells[GRID_SIZE][GRID_SIZE];
} Grid;

void initGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid->cells[i][j].x = (i * CELL_SIZE) % GRID_SIZE;
            grid->cells[i][j].y = (j * CELL_SIZE) % GRID_SIZE;
            if (i % 2 == 0 && j % 2 == 0) {
                grid->cells[i][j].x += CELL_SIZE / 2;
                grid->cells[i][j].y += CELL_SIZE / 2;
            }
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j, k;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            k = 0;
            if (grid->cells[i][j].x - CELL_SIZE / 2 < 0) {
                k++;
            }
            if (grid->cells[i][j].x + CELL_SIZE / 2 > GRID_SIZE - 1) {
                k++;
            }
            if (grid->cells[i][j].y - CELL_SIZE / 2 < 0) {
                k++;
            }
            if (grid->cells[i][j].y + CELL_SIZE / 2 > GRID_SIZE - 1) {
                k++;
            }
            if (k == 2) {
                grid->cells[i][j].x += CELL_SIZE / 2;
                grid->cells[i][j].y += CELL_SIZE / 2;
            }
        }
    }
}

void drawGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            printf("{%d, %d}", grid->cells[i][j].x, grid->cells[i][j].y);
            if (grid->cells[i][j].x == GRID_SIZE / 2) {
                printf(" (alive)");
            } else {
                printf(" (dead)");
            }
            printf("\n");
        }
    }
}

int main() {
    srand(time(NULL));
    Grid grid;
    initGrid(&grid);
    for (int i = 0; i < GENERATIONS; i++) {
        updateGrid(&grid);
        drawGrid(&grid);
        printf("Generation %d\n", i + 1);
    }
    return 0;
}