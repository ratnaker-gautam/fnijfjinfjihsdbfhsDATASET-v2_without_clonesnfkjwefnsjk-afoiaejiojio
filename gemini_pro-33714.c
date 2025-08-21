//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: standalone
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Grid dimensions
#define ROWS 10
#define COLS 10

// Initialize the grid
int grid[ROWS][COLS];

// Function to generate a random grid
void generate_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Generate a random number between 0 and 1
            int r = rand() % 2;
            // If the random number is 1, set the cell to open
            grid[i][j] = r;
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Print the cell
            printf("%d ", grid[i][j]);
        }
        // Newline
        printf("\n");
    }
}

// Function to check if a cell is open
int is_open(int row, int col) {
    // Check if the cell is within the grid bounds
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return 0;
    }
    // Check if the cell is open
    return grid[row][col] == 1;
}

// Function to perform the percolation simulation
int simulate_percolation() {
    // Initialize the number of open cells to 0
    int num_open = 0;
    // Loop through each cell in the grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Check if the cell is open
            if (is_open(i, j)) {
                // Increment the number of open cells
                num_open++;
                // Check if the cell is in the top row
                if (i == 0) {
                    // If the cell is in the top row, it is part of the percolating cluster
                    return 1;
                }
                // Check if the cell is below another open cell
                for (int k = i - 1; k >= 0; k--) {
                    if (is_open(k, j)) {
                        // If the cell is below another open cell, it is part of the percolating cluster
                        return 1;
                    }
                }
            }
        }
    }
    // If no percolating cluster is found, return 0
    return 0;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));
    // Generate a random grid
    generate_grid();
    // Print the grid
    printf("Grid:\n");
    print_grid();
    // Perform the percolation simulation
    int result = simulate_percolation();
    // Print the result
    printf("Percolation result: %d\n", result);
    return 0;
}