//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 100

// Function to initialize the grid with random values
void initGrid(int grid[SIZE][SIZE]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2; // 0 = blocked, 1 = open
        }
    }
}

// Function to print the grid
void printGrid(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                printf("X ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Function to simulate percolation
void simulatePercolation(int grid[SIZE][SIZE]) {
    int i, j, k, count = 0;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 0) {
        return;
    }
    int x, y;
    for (k = 0; k < count; k++) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (grid[x][y] == 1) {
            grid[x][y] = 0;
            simulatePercolation(grid);
        }
    }
}

int main() {
    int grid[SIZE][SIZE];
    initGrid(grid);
    printGrid(grid);
    simulatePercolation(grid);
    return 0;
}