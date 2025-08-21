//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10 // size of the grid

void init_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

int count_neighbors(int grid[SIZE][SIZE], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(x + i + SIZE) % SIZE][(y + j + SIZE) % SIZE] == 1) {
                count++;
            }
        }
    }
    return count;
}

void percolate(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                int neighbors = count_neighbors(grid, i, j);
                if (neighbors == 0) {
                    grid[i][j] = 0;
                } else if (neighbors > 3) {
                    grid[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    int grid[SIZE][SIZE];
    init_grid(grid);
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
            }
        }
    }
    printf("Initial grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    percolate(grid);
    printf("\nFinal grid:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    return 0;
}