//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Struct to represent a cell
typedef struct {
    int x; // position x
    int y; // position y
    int state; // state (0=dead, 1=alive)
} Cell;

// Function to initialize the grid
void initGrid(Cell grid[100][100]) {
    int i, j;
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].state = (rand() % 2) ? 1 : 0; // initialize cells with random state
        }
    }
}

// Function to iterate through the grid and update cell states
void updateGrid(Cell grid[100][100]) {
    int i, j;
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            // Check for cell division
            if (grid[i][j].state == 1 && (rand() % 10) == 0) {
                // Randomly select a neighboring cell to divide into
                int x = grid[i][j].x + (rand() % 2) - 1;
                int y = grid[i][j].y + (rand() % 2) - 1;
                if (x >= 0 && x < 100 && y >= 0 && y < 100) {
                    // Update the grid with the new cell
                    grid[x][y].x = i;
                    grid[x][y].y = j;
                    grid[x][y].state = grid[i][j].state;
                }
            }

            // Check for cell mutation
            if (grid[i][j].state == 1 && (rand() % 10) == 0) {
                // Randomly flip the cell state
                grid[i][j].state = (grid[i][j].state == 1) ? 0 : 1;
            }

            // Update the cell state based on neighboring cells
            int numAliveNeighbors = 0;
            int numDeadNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0 || grid[i + k][j + l].state == 0) {
                        continue;
                    }
                    numAliveNeighbors++;
                }
            }
            if (numAliveNeighbors < 2 || numAliveNeighbors > 3) {
                grid[i][j].state = 0; // die if too few or too many alive neighbors
            }
        }
    }
}

// Main function
int main() {
    // Initialize the grid
    Cell grid[100][100];
    initGrid(grid);

    // Iterate through the grid and update cell states for 100 generations
    for (int generation = 0; generation < 100; generation++) {
        updateGrid(grid);
    }

    // Print the final state of the grid
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%d ", grid[i][j].state);
        }
        printf("\n");
    }

    return 0;
}