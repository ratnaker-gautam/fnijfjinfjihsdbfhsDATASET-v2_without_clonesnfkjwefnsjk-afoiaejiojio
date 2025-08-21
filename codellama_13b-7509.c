//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: synchronous
// Game of Life Example Program in C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 100

// Function to generate a random initial state for the grid
void init_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Function to print the current state of the grid
void print_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to update the state of the grid based on the Game of Life rules
void update_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    int temp_grid[GRID_SIZE][GRID_SIZE];

    // Copy the current state of the grid to the temporary grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            temp_grid[i][j] = grid[i][j];
        }
    }

    // Update the state of the grid based on the Game of Life rules
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int alive_neighbors = 0;

            // Check the number of alive neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < GRID_SIZE && j + l >= 0 && j + l < GRID_SIZE) {
                        if (grid[i + k][j + l] == 1) {
                            alive_neighbors++;
                        }
                    }
                }
            }

            // Apply the Game of Life rules
            if (grid[i][j] == 1) {
                if (alive_neighbors < 2) {
                    temp_grid[i][j] = 0; // Die of loneliness
                } else if (alive_neighbors > 3) {
                    temp_grid[i][j] = 0; // Overpopulation
                } else {
                    temp_grid[i][j] = 1; // Survive
                }
            } else {
                if (alive_neighbors == 3) {
                    temp_grid[i][j] = 1; // Reproduction
                } else {
                    temp_grid[i][j] = 0; // Stay dead
                }
            }
        }
    }

    // Copy the updated state of the grid back to the original grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = temp_grid[i][j];
        }
    }
}

int main() {
    srand(time(NULL));

    // Initialize the grid with a random initial state
    int grid[GRID_SIZE][GRID_SIZE];
    init_grid(grid);

    // Print the initial state of the grid
    print_grid(grid);

    // Update the state of the grid 100 times
    for (int i = 0; i < 100; i++) {
        update_grid(grid);
    }

    // Print the final state of the grid
    print_grid(grid);

    return 0;
}