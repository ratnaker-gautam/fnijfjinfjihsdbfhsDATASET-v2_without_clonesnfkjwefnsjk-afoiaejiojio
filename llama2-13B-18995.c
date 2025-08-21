//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent a cell in the game of life
typedef struct {
    int alive;  // Whether the cell is alive or not
    int born;   // Whether the cell was born this generation
} Cell;

// Function to initialize the grid with random values
void initGrid(Cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = rand() % 2;
            grid[i][j].born = 0;
        }
    }
}

// Function to update the grid based on the game of life rules
void updateGrid(Cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // If the cell is alive and has two alive neighbors, leave it alive
            if (grid[i][j].alive && grid[i][j].born && (grid[i][j-1].alive || grid[i][j+1].alive) && (grid[i-1][j].alive || grid[i+1][j].alive)) {
                grid[i][j].alive = 1;
            }
            // If the cell is alive and has three alive neighbors, make it born
            else if (grid[i][j].alive && grid[i][j].born && (grid[i][j-1].alive && grid[i][j+1].alive && grid[i-1][j].alive && grid[i+1][j].alive)) {
                grid[i][j].born = 1;
            }
            // If the cell is dead and has three alive neighbors, make it alive
            else if (!grid[i][j].alive && grid[i][j].born && (grid[i][j-1].alive && grid[i][j+1].alive && grid[i-1][j].alive && grid[i+1][j].alive)) {
                grid[i][j].alive = 1;
            }
            // Otherwise, leave the cell alone
            else {
                grid[i][j].alive = 0;
            }
        }
    }
}

int main() {
    // Create a 2D array to store the grid
    Cell grid[WIDTH][HEIGHT];
    initGrid(grid);

    // Generate a random initial state
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = rand() % 2;
        }
    }

    // Update the grid for a given number of generations
    for (int gen = 0; gen < 100; gen++) {
        updateGrid(grid);
    }

    // Print the final state of the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", grid[i][j].alive);
        }
        printf("\n");
    }

    return 0;
}