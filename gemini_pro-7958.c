//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20
#define GENERATIONS 20

// Function to print the grid
void print_grid(int grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to get the number of live neighbors of a cell
int get_num_live_neighbors(int grid[ROWS][COLS], int row, int col) {
    int num_live_neighbors = 0;

    // Check the cells around the given cell
    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            // Make sure we don't go out of bounds
            if (i >= 0 && i < ROWS && j >= 0 && j < COLS) {
                // Don't count the cell itself
                if (i != row || j != col) {
                    // Increment the number of live neighbors if the cell is alive
                    if (grid[i][j] == 1) {
                        num_live_neighbors++;
                    }
                }
            }
        }
    }

    return num_live_neighbors;
}

// Function to update the grid based on the rules of the Game of Life
void update_grid(int grid[ROWS][COLS]) {
    // Create a temporary grid to store the updated values
    int new_grid[ROWS][COLS];

    // Iterate over each cell in the grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Get the number of live neighbors of the cell
            int num_live_neighbors = get_num_live_neighbors(grid, i, j);

            // Apply the rules of the Game of Life
            if (grid[i][j] == 1) {
                // A live cell with 2 or 3 live neighbors survives
                if (num_live_neighbors == 2 || num_live_neighbors == 3) {
                    new_grid[i][j] = 1;
                }
                // Otherwise, the cell dies
                else {
                    new_grid[i][j] = 0;
                }
            }
            else {
                // A dead cell with exactly 3 live neighbors is born
                if (num_live_neighbors == 3) {
                    new_grid[i][j] = 1;
                }
                // Otherwise, the cell remains dead
                else {
                    new_grid[i][j] = 0;
                }
            }
        }
    }

    // Copy the updated values back to the original grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a grid and initialize it with random values
    int grid[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Print the initial grid
    printf("Initial grid:\n");
    print_grid(grid);

    printf("Generations:\n");
    // Update the grid for the specified number of generations
    for (int generation = 0; generation < GENERATIONS; generation++) {
        printf("\nGeneration %d:\n", generation + 1);
        update_grid(grid);
        print_grid(grid);
    }

    return 0;
}