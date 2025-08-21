//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 20

enum cell_state {
    EMPTY = 0,
    OCCUPIED = 1,
    PERCOLATED = 2
};

int grid[GRID_SIZE][GRID_SIZE];

int main() {
    srand(time(NULL));

    // Initialize the grid to be empty
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }

    // Randomly fill the grid with occupied cells
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = OCCUPIED;
            }
        }
    }

    // Percolate the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i][0] == OCCUPIED) {
            dfs(i, 0);
        }
    }

    // Print the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            switch (grid[i][j]) {
                case EMPTY:
                    printf(".");
                    break;
                case OCCUPIED:
                    printf("#");
                    break;
                case PERCOLATED:
                    printf("X");
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}

void dfs(int i, int j) {
    if (i < 0 || i >= GRID_SIZE || j < 0 || j >= GRID_SIZE) {
        return;
    }

    if (grid[i][j] != OCCUPIED) {
        return;
    }

    grid[i][j] = PERCOLATED;

    dfs(i - 1, j);
    dfs(i + 1, j);
    dfs(i, j - 1);
    dfs(i, j + 1);
}