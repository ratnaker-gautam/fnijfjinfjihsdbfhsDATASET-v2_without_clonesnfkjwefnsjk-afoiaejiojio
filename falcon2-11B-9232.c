//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 10

// Function to print the grid to the console
void printGrid(int grid[][GRID_SIZE], int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%3d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the grid
    int grid[GRID_SIZE][GRID_SIZE];

    // Set dimensions
    int width = GRID_SIZE;
    int height = GRID_SIZE;

    // Initialize all elements to 0
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            grid[i][j] = 0;
        }
    }

    // Simulate percolation process
    for (int k = 0; k < 1000; k++) {
        int numOpen = 0;

        // Loop through each element in the grid
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                // Check if element is connected to at least one open element
                if (grid[i][j] && (isConnected(i, j, grid, width, height))) {
                    grid[i][j] = 1; // Mark as open
                    numOpen++;
                }
            }
        }

        // Check if any new open elements were found
        if (numOpen > 0) {
            printf("Percolation occurred at iteration %d\n", k);
            break;
        }
    }

    // Print final grid
    printf("Final grid:\n");
    printGrid(grid, width, height);

    return 0;
}

// Function to check if an element is connected to at least one open element
int isConnected(int i, int j, int grid[][GRID_SIZE], int width, int height) {
    // Check top-left neighbor
    if (i > 0 && j > 0 && grid[i - 1][j - 1]) {
        return 1;
    }

    // Check top-right neighbor
    if (i > 0 && grid[i - 1][j]) {
        return 1;
    }

    // Check bottom-left neighbor
    if (i < width - 1 && j > 0 && grid[i + 1][j - 1]) {
        return 1;
    }

    // Check bottom-right neighbor
    if (i < width - 1 && grid[i + 1][j]) {
        return 1;
    }

    // Check top-center neighbor
    if (j > 0 && grid[i][j - 1]) {
        return 1;
    }

    // Check bottom-center neighbor
    if (j < height - 1 && grid[i][j + 1]) {
        return 1;
    }

    // Check left-center neighbor
    if (i > 0 && grid[i - 1][j]) {
        return 1;
    }

    // Check right-center neighbor
    if (i < width - 1 && grid[i + 1][j]) {
        return 1;
    }

    return 0;
}