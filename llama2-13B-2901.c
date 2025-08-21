//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// Structure to represent a cell in the grid
typedef struct {
    int alive;    // Whether the cell is alive or not
    int next;    // The next state of the cell (for the next iteration)
} Cell;

// Function to initialise the grid with random alive cells
void initGrid(Cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = (rand() % 2) == 0;
            grid[i][j].next = grid[i][j].alive;
        }
    }
}

// Function to iterate the grid and update the states of the cells
void updateGrid(Cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i][j].next == 1) {
                // If the cell is alive and has two or three alive neighbors, leave it alive
                if (grid[i][j].alive && (grid[i][j].alive + grid[i][j + 1].alive + grid[i][j + 2].alive) >= 2) {
                    grid[i][j].next = 1;
                } else {
                    // If the cell is alive and has less than two alive neighbors, die
                    if (grid[i][j].alive && (grid[i][j].alive + grid[i][j + 1].alive + grid[i][j + 2].alive) < 2) {
                        grid[i][j].next = 0;
                    }
                }
            } else {
                // If the cell is dead and has three alive neighbors, come to life
                if (!grid[i][j].alive && (grid[i][j].alive + grid[i][j + 1].alive + grid[i][j + 2].alive) >= 3) {
                    grid[i][j].next = 1;
                }
            }
        }
    }
}

// Function to print the grid
void printGrid(Cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i][j].alive) {
                printf("1 ");
            } else {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialise the grid
    Cell grid[WIDTH][HEIGHT];
    initGrid(grid);

    // Iterate the grid for a specified number of generations
    int generations = 10;
    for (int i = 0; i < generations; i++) {
        updateGrid(grid);
    }

    // Print the final state of the grid
    printGrid(grid);

    return 0;
}