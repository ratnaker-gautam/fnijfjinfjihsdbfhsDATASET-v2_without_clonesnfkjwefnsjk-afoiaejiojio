//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

// Structure to represent a cell in the grid
typedef struct {
    int alive;
} Cell;

// Function to initialize the grid with random alive cells
void initGrid(Cell grid[GRID_SIZE][CELL_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < CELL_SIZE; j++) {
            grid[i][j].alive = (rand() % 2) ? 1 : 0;
        }
    }
}

// Function to draw the grid
void drawGrid(Cell grid[GRID_SIZE][CELL_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < CELL_SIZE; j++) {
            if (grid[i][j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to update the grid based on the rules of the Game of Life
void updateGrid(Cell grid[GRID_SIZE][CELL_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < CELL_SIZE; j++) {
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
            
            // Update the cell based on the number of alive neighbors
            if (aliveNeighbors < 2) {
                grid[i][j].alive = 0;
            } else if (aliveNeighbors > 3) {
                grid[i][j].alive = 0;
            } else {
                grid[i][j].alive = 1;
            }
        }
    }
}

int main() {
    // Initialize the grid
    Cell grid[GRID_SIZE][CELL_SIZE];
    initGrid(grid);

    // Draw the grid
    drawGrid(grid);

    // Update the grid for 100 generations
    for (int i = 0; i < 100; i++) {
        updateGrid(grid);
    }

    // Draw the final grid
    drawGrid(grid);

    return 0;
}