//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

// Structure to represent a cell in the grid
typedef struct {
    int alive;  // Whether the cell is alive or not
    int neighbors;  // Number of alive neighbors
} Cell;

// Function to initialize the grid with random values
void initGrid(Cell grid[][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = rand() % 2;
            grid[i][j].neighbors = 0;
        }
    }
}

// Function to apply the Game of Life rules
void applyRules(Cell grid[][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Count the number of alive neighbors
            int aliveNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int m = -1; m <= 1; m++) {
                    if (k == 0 || m == 0) continue;
                    if (grid[i + k][j + m].alive) {
                        aliveNeighbors++;
                    }
                }
            }

            // Update the cell's state based on the number of alive neighbors
            if (grid[i][j].alive && aliveNeighbors < 2) {
                grid[i][j].alive = 0;  // If alive and has fewer than 2 alive neighbors, die
            } else if (!grid[i][j].alive && aliveNeighbors >= 2) {
                grid[i][j].alive = 1;  // If dead and has exactly 3 alive neighbors, come to life
            }
            grid[i][j].neighbors = aliveNeighbors;
        }
    }
}

// Main function
int main() {
    // Create a 2D array to store the grid
    Cell grid[WIDTH][HEIGHT];
    initGrid(grid);

    // Run the Game of Life for 100 generations
    for (int i = 0; i < 100; i++) {
        applyRules(grid);
    }

    // Print the final state of the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d", grid[i][j].alive);
        }
        printf("\n");
    }

    return 0;
}