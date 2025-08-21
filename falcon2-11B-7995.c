//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the Game of Life rules
#define ALIVE 1
#define DEAD 0

// Define the grid size
#define GRID_SIZE 20

// Define the Game of Life grid
int grid[GRID_SIZE][GRID_SIZE];

// Define the function to initialize the grid
void initializeGrid() {
    // Initialize all cells to dead
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = DEAD;
        }
    }
}

// Define the function to print the grid
void printGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Define the function to apply the Game of Life rules
void applyRules() {
    // Iterate over each cell
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Count the number of live neighbors
            int liveNeighbors = 0;

            // Check the top row
            if (i > 0) {
                liveNeighbors += grid[i-1][j];
            }

            // Check the bottom row
            if (i < GRID_SIZE-1) {
                liveNeighbors += grid[i+1][j];
            }

            // Check the left column
            if (j > 0) {
                liveNeighbors += grid[i][j-1];
            }

            // Check the right column
            if (j < GRID_SIZE-1) {
                liveNeighbors += grid[i][j+1];
            }

            // Apply the Game of Life rules
            if (grid[i][j] == ALIVE && (liveNeighbors < 2 || liveNeighbors > 3)) {
                grid[i][j] = DEAD;
            } else if (grid[i][j] == DEAD && liveNeighbors == 3) {
                grid[i][j] = ALIVE;
            }
        }
    }
}

// Define the main function
int main() {
    // Initialize the grid
    initializeGrid();

    // Print the initial grid
    printf("Initial grid:\n");
    printGrid();

    // Apply the Game of Life rules for 10 generations
    for (int i = 0; i < 10; i++) {
        // Apply the rules
        applyRules();

        // Print the grid after each generation
        printf("\nGeneration %d:\n", i+1);
        printGrid();

        // Sleep for 1 second to visualize the grid change
        sleep(1);
    }

    return 0;
}