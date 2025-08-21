//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Constants
#define ROWS 10 // Number of rows in the grid
#define COLS 10 // Number of columns in the grid
#define ITERATIONS 100 // Number of iterations to run the simulation

// Grid of cells
int grid[ROWS][COLS];

// Function to initialize the grid with random values
void initialize() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2; // 0 for dead cell, 1 for alive cell
        }
    }
}

// Function to print the grid
void print() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to count the number of alive neighbors of a cell
int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue; // Skip the cell itself
            }
            int neighbor_row = row + i;
            int neighbor_col = col + j;
            // Wrap around the edges of the grid
            if (neighbor_row < 0) {
                neighbor_row = ROWS - 1;
            } else if (neighbor_row >= ROWS) {
                neighbor_row = 0;
            }
            if (neighbor_col < 0) {
                neighbor_col = COLS - 1;
            } else if (neighbor_col >= COLS) {
                neighbor_col = 0;
            }
            count += grid[neighbor_row][neighbor_col];
        }
    }
    return count;
}

// Function to apply the rules of the Game of Life to the grid
void update() {
    int next_grid[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            // Apply the rules of the Game of Life
            if (grid[i][j] == 1) { // Alive cell
                if (neighbors < 2 || neighbors > 3) {
                    next_grid[i][j] = 0; // Cell dies
                } else {
                    next_grid[i][j] = 1; // Cell stays alive
                }
            } else { // Dead cell
                if (neighbors == 3) {
                    next_grid[i][j] = 1; // Cell comes to life
                } else {
                    next_grid[i][j] = 0; // Cell stays dead
                }
            }
        }
    }
    // Copy the next grid into the current grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = next_grid[i][j];
        }
    }
}

int main() {
    // Initialize the grid
    initialize();

    // Print the initial grid
    printf("Initial grid:\n");
    print();

    // Run the simulation for the specified number of iterations
    printf("\nRunning simulation for %d iterations:\n", ITERATIONS);
    for (int i = 0; i < ITERATIONS; i++) {
        // Update the grid
        update();

        // Print the grid
        printf("\nIteration %d:\n", i + 1);
        print();
    }

    return 0;
}