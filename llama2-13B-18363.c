//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a cell
typedef struct {
    int x; // Position of the cell on the x-axis
    int y; // Position of the cell on the y-axis
    int alive; // Whether the cell is alive or not
} Cell;

// Function to initialize the grid with random cells
void initGrid(Cell grid[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            // Set the cell to be alive with a 50% chance
            if (rand() % 2) {
                grid[i][j].alive = 1;
            } else {
                grid[i][j].alive = 0;
            }
        }
    }
}

// Function to apply the Game of Life rules
void applyRules(Cell grid[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            // Check the alive neighbors of the cell
            int aliveNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) {
                        continue;
                    }
                    if (grid[i + k][j + l].alive) {
                        aliveNeighbors++;
                    }
                }
            }

            // Apply the rules based on the number of alive neighbors
            if (aliveNeighbors < 2) {
                grid[i][j].alive = 0; // If the cell has fewer than 2 alive neighbors, it dies
            } else if (aliveNeighbors > 3) {
                grid[i][j].alive = 0; // If the cell has more than 3 alive neighbors, it dies
            } else {
                grid[i][j].alive = 1; // If the cell has 2 or 3 alive neighbors, it stays alive
            }
        }
    }
}

// Function to draw the grid
void drawGrid(Cell grid[10][10]) {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (grid[i][j].alive) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the grid with random cells
    Cell grid[10][10];
    initGrid(grid);

    // Apply the Game of Life rules for 10 generations
    for (int i = 0; i < 10; i++) {
        applyRules(grid);
    }

    // Draw the final state of the grid
    drawGrid(grid);

    return 0;
}