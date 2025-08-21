//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Sherlock Holmes
// Sherlock Holmes: The Case of the Vanishing Grid

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 10
#define GRID_HEIGHT 10

// Cell states
#define OPEN 1
#define CLOSED 0

// Initialize the grid
int grid[GRID_WIDTH][GRID_HEIGHT];
int visited[GRID_WIDTH][GRID_HEIGHT];

// Function to open a cell
void openCell(int x, int y) {
    if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT || grid[x][y] == CLOSED) {
        return;
    }

    grid[x][y] = OPEN;

    // Visit the cell
    visited[x][y] = 1;

    // Recursively open neighboring cells
    openCell(x - 1, y);
    openCell(x + 1, y);
    openCell(x, y - 1);
    openCell(x, y + 1);
}

// Function to check if a path exists
int checkPath() {
    // Start from the top-left corner
    openCell(0, 0);

    // Check if the bottom-right corner has been visited
    return visited[GRID_WIDTH - 1][GRID_HEIGHT - 1];
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the grid
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Check if a path exists
    int pathExists = checkPath();

    // Print the grid
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            printf("%d", grid[i][j]);
        }
        printf("\n");
    }

    // Print the result
    if (pathExists) {
        printf("There is a path through the grid.\n");
    } else {
        printf("There is no path through the grid.\n");
    }

    return 0;
}