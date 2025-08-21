//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_WIDTH 10
#define CELL_HEIGHT 10
#define MAX_GENERATIONS 100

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
            grid->cells[i][j].x = i % 2 == 0 ? 1 : 0;
            grid->cells[i][j].y = j % 2 == 0 ? 1 : 0;
        }
    }
}

void updateGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cells[i][j].x && grid->cells[i][j].y) {
                // Alive cell has two alive neighbors, keep it alive
                grid->cells[i][j].x = 1;
            } else if (!grid->cells[i][j].x && grid->cells[i][j].y) {
                // Dead cell has one alive neighbor, turn it alive
                grid->cells[i][j].x = 1;
            } else if (grid->cells[i][j].x && !grid->cells[i][j].y) {
                // Alive cell has one dead neighbor, turn it dead
                grid->cells[i][j].x = 0;
            } else {
                // Dead cell has two dead neighbors, keep it dead
                grid->cells[i][j].x = 0;
            }
        }
    }
}

void printGrid(Grid *grid) {
    int i, j;
    for (i = 0; i < CELL_WIDTH; i++) {
        for (j = 0; j < CELL_HEIGHT; j++) {
            if (grid->cells[i][j].x) {
                printf("O");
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

    for (int generation = 0; generation < MAX_GENERATIONS; generation++) {
        updateGrid(&grid);
        printGrid(&grid);

        if (rand() % 10 == 0) {
            // Apply random mutation to one cell
            int i = rand() % CELL_WIDTH;
            int j = rand() % CELL_HEIGHT;
            grid.cells[i][j].x = 1 - grid.cells[i][j].x;
        }
    }

    return 0;
}