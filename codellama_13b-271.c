//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: minimalist
/*
 * A minimalist Game of Life program in C
 *
 * The Game of Life is a cellular automaton devised by John Conway in 1970
 * It is a 0-player game, meaning that its evolution is determined by its initial state,
 * requiring no further input. One interacts with the Game of Life by creating an initial
 * configuration and observing how it evolves.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define NUM_STEPS 1000

// Define the initial state of the grid
int grid[WIDTH][HEIGHT] = {
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0}
};

// Define the rules of the Game of Life
void update_grid(int grid[WIDTH][HEIGHT]) {
    int new_grid[WIDTH][HEIGHT] = {0};
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int num_neighbors = 0;
            // Count the number of alive neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < WIDTH && j + l >= 0 && j + l < HEIGHT) {
                        num_neighbors += grid[i + k][j + l];
                    }
                }
            }
            // Apply the rules of the Game of Life
            if (grid[i][j] == 1) {
                new_grid[i][j] = (num_neighbors == 2 || num_neighbors == 3) ? 1 : 0;
            } else {
                new_grid[i][j] = (num_neighbors == 3) ? 1 : 0;
            }
        }
    }
    // Update the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Print the grid
void print_grid(int grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Set the initial state of the grid
    grid[WIDTH/2][HEIGHT/2] = 1;
    grid[WIDTH/2][HEIGHT/2-1] = 1;
    grid[WIDTH/2][HEIGHT/2+1] = 1;
    grid[WIDTH/2-1][HEIGHT/2] = 1;
    grid[WIDTH/2+1][HEIGHT/2] = 1;

    // Update the grid for a number of steps
    for (int i = 0; i < NUM_STEPS; i++) {
        update_grid(grid);
        print_grid(grid);
        printf("\n");
    }

    return 0;
}