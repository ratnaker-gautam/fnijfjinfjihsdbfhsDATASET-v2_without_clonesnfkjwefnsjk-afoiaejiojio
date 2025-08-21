//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: thoughtful
/*
 * Percolation Simulator
 *
 * This program simulates the percolation of water through a porous medium.
 * It generates a 2D grid of randomly placed pores and then simulates the
 * flow of water through the pores.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define PERC_THRESH 0.5

// Structure to represent a cell in the grid
typedef struct {
    int x;
    int y;
    int is_water;
} cell_t;

// Function to generate a random integer between min and max inclusive
int rand_int(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Function to initialize the grid with random pores
void init_grid(cell_t grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].is_water = 0;
        }
    }

    for (int i = 0; i < GRID_SIZE * GRID_SIZE / 10; i++) {
        int x = rand_int(0, GRID_SIZE - 1);
        int y = rand_int(0, GRID_SIZE - 1);
        grid[x][y].is_water = 1;
    }
}

// Function to check if the percolation threshold has been reached
int percolation_thresh(cell_t grid[GRID_SIZE][GRID_SIZE]) {
    int count = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].is_water == 1) {
                count++;
            }
        }
    }

    return (count / (float)(GRID_SIZE * GRID_SIZE)) >= PERC_THRESH;
}

// Function to simulate the flow of water through the pores
void simulate(cell_t grid[GRID_SIZE][GRID_SIZE]) {
    while (!percolation_thresh(grid)) {
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                if (grid[i][j].is_water == 0) {
                    int x = i + rand_int(-1, 1);
                    int y = j + rand_int(-1, 1);

                    if (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE && grid[x][y].is_water == 1) {
                        grid[i][j].is_water = 1;
                    }
                }
            }
        }
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize grid
    cell_t grid[GRID_SIZE][GRID_SIZE];
    init_grid(grid);

    // Simulate water flow
    simulate(grid);

    // Print final state of grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j].is_water);
        }
        printf("\n");
    }

    return 0;
}