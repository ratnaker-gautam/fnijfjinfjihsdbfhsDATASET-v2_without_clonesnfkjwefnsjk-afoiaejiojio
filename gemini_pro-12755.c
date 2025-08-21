//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // Grid size

// Grid cell states
#define BLOCKED 0
#define OPEN 1
#define PERCOLATED 2

// Function to generate a random grid
void generate_grid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Function to print the grid
void print_grid(int grid[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is percolated
int is_percolated(int grid[N][N], int i, int j) {
    return grid[i][j] == PERCOLATED;
}

// Function to check if a cell is open
int is_open(int grid[N][N], int i, int j) {
    return grid[i][j] == OPEN;
}

// Function to check if a cell is blocked
int is_blocked(int grid[N][N], int i, int j) {
    return grid[i][j] == BLOCKED;
}

// Function to check if a cell is on the top row
int is_on_top_row(int i) {
    return i == 0;
}

// Function to check if a cell is on the bottom row
int is_on_bottom_row(int i) {
    return i == N - 1;
}

// Function to check if a cell is on the left column
int is_on_left_column(int j) {
    return j == 0;
}

// Function to check if a cell is on the right column
int is_on_right_column(int j) {
    return j == N - 1;
}

// Function to check if a cell is on the edge of the grid
int is_on_edge(int grid[N][N], int i, int j) {
    return is_on_top_row(i) || is_on_bottom_row(i) || is_on_left_column(j) || is_on_right_column(j);
}

// Function to check if a cell is adjacent to a percolated cell
int is_adjacent_to_percolated(int grid[N][N], int i, int j) {
    for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
            if (i + di >= 0 && i + di < N && j + dj >= 0 && j + dj < N && is_percolated(grid, i + di, j + dj)) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to simulate percolation
void simulate_percolation(int grid[N][N]) {
    // Open the top row
    for (int j = 0; j < N; j++) {
        grid[0][j] = OPEN;
    }

    // Iterate over the grid
    for (int i = 1; i < N; i++) {
        for (int j = 0; j < N; j++) {
            // If the cell is open
            if (is_open(grid, i, j)) {
                // Check if the cell is adjacent to a percolated cell
                if (is_adjacent_to_percolated(grid, i, j)) {
                    // If it is, percolate the cell
                    grid[i][j] = PERCOLATED;
                }
            }
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a grid
    int grid[N][N];
    generate_grid(grid);

    // Simulate percolation
    simulate_percolation(grid);

    // Print the grid
    print_grid(grid);

    return 0;
}