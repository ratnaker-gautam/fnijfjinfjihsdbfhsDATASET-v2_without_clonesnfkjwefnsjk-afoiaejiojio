//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 20
#define COLS 20

int main() {
    int grid[ROWS][COLS]; // Initialize the grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 1; // Set all cells to alive
        }
    }

    int aliveCells = 0; // Keep track of the number of alive cells

    while (true) {
        printf("\n\n"); // Render the grid
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (grid[i][j]) {
                    printf("O"); // Print alive cells as 'O'
                } else {
                    printf(" "); // Print dead cells as''
                }
            }
            printf("\n"); // Print newline
        }
        printf("\nAlive cells: %d\n", aliveCells);

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                int neighbors = 0; // Keep track of the number of neighbors

                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (i + k >= 0 && i + k < ROWS && j + l >= 0 && j + l < COLS) {
                            if (grid[i + k][j + l]) {
                                neighbors++; // Add a neighbor
                            }
                        }
                    }
                }
                if (grid[i][j] &&!(neighbors == 2 || neighbors == 3)) { // If the cell is alive and has less than 2 or more than 3 neighbors, it dies
                    grid[i][j] = 0; // Set the cell to dead
                } else if (!grid[i][j] && neighbors == 3) { // If the cell is dead and has exactly 3 neighbors, it becomes alive
                    grid[i][j] = 1; // Set the cell to alive
                }
            }
        }
        aliveCells = 0; // Reset the alive cells counter
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (grid[i][j]) {
                    aliveCells++; // Add an alive cell
                }
            }
        }
    }

    return 0;
}