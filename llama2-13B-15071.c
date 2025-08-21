//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent a cell in the grid
typedef struct {
    int alive;   // Whether the cell is alive or not
    int neighbors; // Number of alive neighbors
} Cell;

// Function to initialize the grid with random values
void initGrid(Cell grid[][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = rand() % 2;
            grid[i][j].neighbors = 0;
        }
    }
}

// Function to update the grid based on the Game of Life rules
void updateGrid(Cell grid[][HEIGHT]) {
    int i, j, k;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Count the number of alive neighbors
            k = 0;
            if (i - 1 >= 0 && grid[i - 1][j].alive) k++;
            if (i + 1 < WIDTH && grid[i + 1][j].alive) k++;
            if (j - 1 >= 0 && grid[i][j - 1].alive) k++;
            if (j + 1 < HEIGHT && grid[i][j + 1].alive) k++;

            // Update the cell based on the number of alive neighbors
            grid[i][j].alive = (k == 2 || k == 3) && grid[i][j].alive;
            grid[i][j].neighbors = k;
        }
    }
}

int main() {
    // Initialize the grid
    Cell grid[WIDTH][HEIGHT];
    initGrid(grid);

    // Update the grid for a few generations
    for (int gen = 0; gen < 10; gen++) {
        updateGrid(grid);
    }

    // Print the final state of the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].alive) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }

    return 0;
}