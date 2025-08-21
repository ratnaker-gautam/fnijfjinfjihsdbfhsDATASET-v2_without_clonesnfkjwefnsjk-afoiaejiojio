//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Define the grid size
    int gridSize = 10;
    int grid[gridSize][gridSize];

    // Initialize the grid with random live cells
    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            grid[i][j] = rand() % 2 == 0? 1 : 0;
        }
    }

    // Print the initial grid
    printf("Initial Grid:\n");
    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Run the Game of Life iterations
    for (int iteration = 0; iteration < 10; iteration++) {
        // Copy the current grid to the next iteration
        for (int i = 0; i < gridSize; i++) {
            for (int j = 0; j < gridSize; j++) {
                grid[i][j] = grid[i][j];
            }
        }

        // Update the next iteration based on the rules of the Game of Life
        for (int i = 0; i < gridSize; i++) {
            for (int j = 0; j < gridSize; j++) {
                // Count the number of live neighbors
                int liveNeighbors = 0;
                if (i > 0 && grid[i-1][j] == 1) liveNeighbors++;
                if (i < gridSize-1 && grid[i+1][j] == 1) liveNeighbors++;
                if (j > 0 && grid[i][j-1] == 1) liveNeighbors++;
                if (j < gridSize-1 && grid[i][j+1] == 1) liveNeighbors++;

                // Update the cell's state based on the number of live neighbors
                if (grid[i][j] == 1 && (liveNeighbors < 2 || liveNeighbors > 3)) grid[i][j] = 0;
                if (grid[i][j] == 0 && liveNeighbors == 3) grid[i][j] = 1;
            }
        }

        // Print the next iteration
        printf("Iteration %d:\n", iteration+1);
        for (int i = 0; i < gridSize; i++) {
            for (int j = 0; j < gridSize; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}