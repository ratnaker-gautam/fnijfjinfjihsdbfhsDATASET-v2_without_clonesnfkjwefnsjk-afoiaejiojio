//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBOURS 8

void createGrid(int grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void printGrid(int grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void countNeighbours(int grid[ROWS][COLS], int x, int y, int count) {
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < COLS && ny >= 0 && ny < ROWS) {
                count += grid[ny][nx];
            }
        }
    }
}

void nextGeneration(int grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int count = 0;
            countNeighbours(grid, i, j, count);
            if (grid[i][j] == 1 && (count < 2 || count > 3)) {
                grid[i][j] = 0;
            } else if (grid[i][j] == 0 && count == 3) {
                grid[i][j] = 1;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int grid[ROWS][COLS];
    createGrid(grid);
    int generation = 0;

    while (1) {
        system("clear");
        printGrid(grid);
        printf("\nGeneration: %d", generation);
        nextGeneration(grid);
        generation++;
        usleep(100000);
    }

    return 0;
}