//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid size
#define SIZE 20

// Number of generations
#define GENERATIONS 100

// Initialize the grid with random values (0 or 1)
void initialize_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Print the grid to the console
void print_grid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Get the number of neighbors of a cell
int get_neighbors(int grid[SIZE][SIZE], int x, int y) {
    int neighbors = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            // Check if the neighbor is within the grid and not the current cell
            if (i >= 0 && i < SIZE && j >= 0 && j < SIZE && !(i == x && j == y)) {
                neighbors += grid[i][j];
            }
        }
    }
    return neighbors;
}

// Update the grid based on the rules of Conway's Game of Life
void update_grid(int grid[SIZE][SIZE]) {
    int new_grid[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int neighbors = get_neighbors(grid, i, j);
            // Apply the rules of Conway's Game of Life
            if (grid[i][j] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    new_grid[i][j] = 0;
                } else {
                    new_grid[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    new_grid[i][j] = 1;
                } else {
                    new_grid[i][j] = 0;
                }
            }
        }
    }
    // Copy the new grid to the original grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid with random values
    int grid[SIZE][SIZE];
    initialize_grid(grid);

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid(grid);

    // Update the grid for a number of generations
    for (int generation = 0; generation < GENERATIONS; generation++) {
        // Update the grid
        update_grid(grid);

        // Print the grid
        printf("Generation %d:\n", generation + 1);
        print_grid(grid);
    }

    return 0;
}