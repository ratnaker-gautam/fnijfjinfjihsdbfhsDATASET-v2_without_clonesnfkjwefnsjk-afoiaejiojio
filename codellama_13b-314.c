//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: realistic
// Game of Life Example Program
// Created by [Your Name]

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 20
#define NUM_COLS 20

// Function prototypes
void print_grid(int grid[NUM_ROWS][NUM_COLS]);
void update_grid(int grid[NUM_ROWS][NUM_COLS]);
int get_neighbor_count(int grid[NUM_ROWS][NUM_COLS], int row, int col);
void set_random_state(int grid[NUM_ROWS][NUM_COLS]);

int main() {
    int grid[NUM_ROWS][NUM_COLS];

    // Initialize the grid with random values
    set_random_state(grid);

    // Print the initial grid
    print_grid(grid);

    // Update the grid for a number of iterations
    for (int i = 0; i < 100; i++) {
        update_grid(grid);
    }

    // Print the final grid
    print_grid(grid);

    return 0;
}

// Function definitions
void print_grid(int grid[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_grid(int grid[NUM_ROWS][NUM_COLS]) {
    int new_grid[NUM_ROWS][NUM_COLS];

    // Loop through each cell in the grid
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            // Get the number of living neighbors
            int neighbor_count = get_neighbor_count(grid, i, j);

            // Apply the Game of Life rules
            if (grid[i][j] == 1) {
                // If the cell is alive and has 2 or 3 living neighbors, it stays alive
                if (neighbor_count == 2 || neighbor_count == 3) {
                    new_grid[i][j] = 1;
                } else {
                    new_grid[i][j] = 0;
                }
            } else {
                // If the cell is dead and has 3 living neighbors, it becomes alive
                if (neighbor_count == 3) {
                    new_grid[i][j] = 1;
                } else {
                    new_grid[i][j] = 0;
                }
            }
        }
    }

    // Copy the updated grid to the original grid
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int get_neighbor_count(int grid[NUM_ROWS][NUM_COLS], int row, int col) {
    int count = 0;

    // Loop through the 8 neighboring cells
    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            // Ignore the current cell
            if (i == row && j == col) {
                continue;
            }

            // Ignore cells that are out of bounds
            if (i < 0 || i >= NUM_ROWS || j < 0 || j >= NUM_COLS) {
                continue;
            }

            // Increment the neighbor count if the neighbor is alive
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }

    return count;
}

void set_random_state(int grid[NUM_ROWS][NUM_COLS]) {
    // Initialize the grid with random values
    srand(time(NULL));
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}