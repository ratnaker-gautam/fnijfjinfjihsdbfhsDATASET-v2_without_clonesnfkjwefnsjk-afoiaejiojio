//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: artistic
/*
 * A Game of Life in C
 * By: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100
#define MAX_ITERATIONS 100

// Define the grid as a 2D array
int grid[GRID_SIZE][GRID_SIZE];

// Define the number of neighbors for each cell
int neighbors[GRID_SIZE][GRID_SIZE];

// Define the next generation of the grid
int next_grid[GRID_SIZE][GRID_SIZE];

// Define the random function
void randomize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Define the neighbor count function
void count_neighbors() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int count = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < GRID_SIZE && j + l >= 0 && j + l < GRID_SIZE) {
                        count += grid[i + k][j + l];
                    }
                }
            }
            neighbors[i][j] = count;
        }
    }
}

// Define the next generation function
void next_generation() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (neighbors[i][j] == 3) {
                next_grid[i][j] = 1;
            } else if (neighbors[i][j] < 2 || neighbors[i][j] > 3) {
                next_grid[i][j] = 0;
            } else {
                next_grid[i][j] = grid[i][j];
            }
        }
    }
}

// Define the display function
void display() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Define the main function
int main() {
    // Initialize the grid and display it
    randomize_grid();
    display();

    // Iterate through the generations
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        count_neighbors();
        next_generation();
        display();
    }

    return 0;
}