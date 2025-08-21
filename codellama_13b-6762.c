//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
// Surrealist Percolation Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define the size of the grid
#define N 20

// Define the percolation threshold
#define PERCOLATION_THRESHOLD 0.5

// Define the grid as a 2D array
bool grid[N][N];

// Function to initialize the grid
void init_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = false;
        }
    }
}

// Function to update the grid
void update_grid(int i, int j) {
    // Check if the current cell is open
    if (grid[i][j]) {
        // If it is open, check if it is connected to the top or bottom row
        if (i == 0 || i == N - 1) {
            // If it is connected to the top or bottom row, mark it as percolated
            grid[i][j] = true;
        } else {
            // If it is not connected to the top or bottom row, check if it is connected to an open cell in the top or bottom row
            if (grid[i - 1][j] || grid[i + 1][j]) {
                // If it is connected to an open cell in the top or bottom row, mark it as percolated
                grid[i][j] = true;
            }
        }
    }
}

// Function to check if the grid is percolated
bool is_percolated() {
    // Check if the number of percolated cells is greater than the percolation threshold
    int percolated_cells = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j]) {
                percolated_cells++;
            }
        }
    }
    return (percolated_cells >= PERCOLATION_THRESHOLD * N * N);
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j]) {
                printf("O ");
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Main function
int main() {
    // Initialize the grid
    init_grid();

    // Open a random cell
    int i = rand() % N;
    int j = rand() % N;
    grid[i][j] = true;

    // Update the grid
    update_grid(i, j);

    // Print the grid
    print_grid();

    // Check if the grid is percolated
    bool percolated = is_percolated();

    // Print the result
    if (percolated) {
        printf("The grid is percolated!\n");
    } else {
        printf("The grid is not percolated.\n");
    }

    return 0;
}