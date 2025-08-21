//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_grid(int grid[][100], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void update_grid(int grid[][100], int rows, int cols, int iteration) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int neighbors = 0;
            // Calculate the number of neighbors for each cell
            neighbors += (grid[i][j-1]!= 0)? 1 : 0; // Up
            neighbors += (grid[i][j+1]!= 0)? 1 : 0; // Down
            neighbors += (grid[i-1][j]!= 0)? 1 : 0; // Left
            neighbors += (grid[i+1][j]!= 0)? 1 : 0; // Right
            neighbors += (grid[i-1][j-1]!= 0)? 1 : 0; // Top-Left
            neighbors += (grid[i-1][j+1]!= 0)? 1 : 0; // Top-Right
            neighbors += (grid[i+1][j-1]!= 0)? 1 : 0; // Bottom-Left
            neighbors += (grid[i+1][j+1]!= 0)? 1 : 0; // Bottom-Right

            // Apply the rules of Conway's Game of Life
            if (grid[i][j] == 0 && neighbors == 3) {
                grid[i][j] = 1; // Birth
            } else if (grid[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                grid[i][j] = 0; // Death
            }
        }
    }
}

int main(int argc, char *argv[]) {
    int grid[100][100];
    srand(time(NULL)); // Initialize the random seed

    // Initialize the grid with random cells
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    int rows = 100;
    int cols = 100;

    // Print the initial grid
    print_grid(grid, rows, cols);

    // Update the grid for each iteration
    for (int i = 0; i < 1000; i++) {
        update_grid(grid, rows, cols, i);

        // Print the updated grid
        print_grid(grid, rows, cols);
    }

    return 0;
}