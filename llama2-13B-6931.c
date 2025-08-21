//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Structure to represent a cell in the grid
typedef struct {
    int x; // Coordinate x of the cell
    int y; // Coordinate y of the cell
    int alive; // Whether the cell is alive or not
} Cell;

// Function to initialize the grid with random values
void initGrid(Cell grid[], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int random = rand() % 2;
            grid[i * size + j].alive = random;
        }
    }
}

// Function to draw the grid
void drawGrid(Cell grid[], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i * size + j].alive) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

// Function to update the grid based on the game's rules
void updateGrid(Cell grid[], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            // Check the alive neighbors of the cell
            int aliveNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0 || i + k < 0 || i + k >= size || j + l < 0 || j + l >= size) {
                        continue;
                    }
                    if (grid[(i + k) * size + (j + l)].alive) {
                        aliveNeighbors++;
                    }
                }
            }
            
            // Update the cell's state based on the number of alive neighbors
            if (aliveNeighbors < 2) {
                grid[i * size + j].alive = 0;
            } else if (aliveNeighbors > 3) {
                grid[i * size + j].alive = 0;
            } else {
                grid[i * size + j].alive = 1;
            }
        }
    }
}

// Main function
int main() {
    int size = 10; // Size of the grid
    Cell grid[size][size]; // Grid of cells

    // Initialize the grid with random values
    initGrid(grid, size);

    // Draw the grid
    drawGrid(grid, size);

    // Update the grid for 10 generations
    for (int gen = 0; gen < 10; gen++) {
        updateGrid(grid, size);
    }

    return 0;
}