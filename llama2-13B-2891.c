//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRID_SIZE 100
#define CELL_SIZE 10

// Structure to represent a cell in the grid
typedef struct {
    int alive; // Whether the cell is alive or not
    int next; // The next state of the cell (for the next iteration)
} Cell;

// Function to initialize the grid with random cells
void initGrid(Cell grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j].alive = (rand() % 2) == 0;
            grid[i][j].next = grid[i][j].alive;
        }
    }
}

// Function to draw the grid
void drawGrid(Cell grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].alive) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to update the grid
void updateGrid(Cell grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (grid[i][j].alive && (grid[i][j].next == 1 || grid[i][j].next == 2)) {
                grid[i][j].next = 1;
            } else if (grid[i][j].alive && (grid[i][j].next == 0 || grid[i][j].next == 3)) {
                // If the cell is alive and has fewer than two alive neighbors, die
                grid[i][j].next = 0;
            } else {
                // If the cell is dead and has exactly three alive neighbors, come to life
                if (grid[i][j].next == 0 && (grid[i][j].alive == 1 && grid[i][j].next == 1 && grid[i][j].next == 2)) {
                    grid[i][j].next = 1;
                }
            }
        }
    }
}

int main() {
    // Initialize the grid
    Cell grid[GRID_SIZE][GRID_SIZE];
    initGrid(grid);

    // Draw the grid
    drawGrid(grid);

    // Loop until the user quits
    while (1) {
        // Update the grid
        updateGrid(grid);

        // Ask the user if they want to quit
        printf("Do you want to quit (y/n)? ");
        char quit = getchar();

        // If the user quit, break out of the loop
        if (quit == 'y' || quit == 'Y') {
            break;
        }
    }

    return 0;
}