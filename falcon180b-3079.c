//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100 // Size of the grid
#define NEIGHBOR_COUNT 8 // Number of neighbors to consider
#define DEAD_CELL 0 // Value for a dead cell
#define LIVE_CELL 1 // Value for a live cell

int grid[SIZE][SIZE]; // The game grid

void initializeGrid(void) {
    int i, j;
    srand(time(NULL)); // Seed the random number generator with the current time
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2; // Randomly set each cell to live or dead
        }
    }
}

void printGrid(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int row, int col) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (row + i >= 0 && row + i < SIZE) && (col + j >= 0 && col + j < SIZE)) {
                count += grid[row + i][col + j];
            }
        }
    }
    return count;
}

void nextGeneration(void) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            int neighbors = countNeighbors(i, j);
            if (grid[i][j] == LIVE_CELL) {
                if (neighbors < 2 || neighbors > 3) {
                    grid[i][j] = DEAD_CELL;
                }
            } else if (grid[i][j] == DEAD_CELL) {
                if (neighbors == 3) {
                    grid[i][j] = LIVE_CELL;
                }
            }
        }
    }
}

int main(void) {
    initializeGrid();
    int generations = 0;
    while (1) {
        printGrid();
        nextGeneration();
        generations++;
        if (generations == 100) {
            break;
        }
    }
    return 0;
}