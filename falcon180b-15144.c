//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Define the size of the grid
#define GRID_SIZE 10

int main() {
    int grid[GRID_SIZE][GRID_SIZE];
    int num_poured = 0;

    // Initialize the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand_int(0, 1);
        }
    }

    // Pour water onto the grid
    int x = rand_int(0, GRID_SIZE - 1);
    int y = rand_int(0, GRID_SIZE - 1);
    grid[y][x] = 1;
    num_poured++;

    // Simulate percolation
    while (num_poured < 50) {
        int x = rand_int(0, GRID_SIZE - 1);
        int y = rand_int(0, GRID_SIZE - 1);

        if (y > 0 && grid[y-1][x] == 1) {
            grid[y][x] = 1;
            num_poured++;
        }

        if (y < GRID_SIZE - 1 && grid[y+1][x] == 1) {
            grid[y][x] = 1;
            num_poured++;
        }

        if (x > 0 && grid[y][x-1] == 1) {
            grid[y][x] = 1;
            num_poured++;
        }

        if (x < GRID_SIZE - 1 && grid[y][x+1] == 1) {
            grid[y][x] = 1;
            num_poured++;
        }
    }

    // Print the final grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}