//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

// Global variables
int grid[WIDTH][HEIGHT];
int aliveCount = 0;

// Function to draw the grid
void drawGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j] == 1) {
                printf("O ");
            } else {
                printf(" .");
            }
        }
        printf("\n");
    }
}

// Function to update the grid
void updateGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Check if the cell is alive and has two or three alive neighbors
            int neighbors = 0;
            if (grid[i][j] == 1 && grid[i][j - 1] == 1 && grid[i][j + 1] == 1) {
                // Cell is alive and has two alive neighbors, leave it alive
                grid[i][j] = 1;
                aliveCount++;
            } else if (grid[i][j] == 1 && grid[i][j - 1] == 1 && grid[i][j + 1] == 0) {
                // Cell is alive and has two alive neighbors, but one of them just died
                // Decrease the alive count and set the cell to dead
                grid[i][j] = 0;
                aliveCount--;
            } else if (grid[i][j] == 1 && grid[i][j - 1] == 0 && grid[i][j + 1] == 1) {
                // Cell is alive and has three alive neighbors, leave it alive
                grid[i][j] = 1;
                aliveCount++;
            } else {
                // Cell is dead and has no alive neighbors, set it to alive
                grid[i][j] = 1;
                aliveCount++;
            }
            neighbors = grid[i][j] == 1 ? 2 : 0;
            printf("Cell %d, %d: %d (neighbors: %d)\n", i, j, grid[i][j], neighbors);
        }
    }
}

int main() {
    // Initialize the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = (rand() % 2) ? 1 : 0;
        }
    }

    // Draw the initial grid
    drawGrid();

    // Update the grid until there are no more alive cells
    while (aliveCount > 0) {
        updateGrid();
    }

    // Draw the final grid
    drawGrid();

    return 0;
}