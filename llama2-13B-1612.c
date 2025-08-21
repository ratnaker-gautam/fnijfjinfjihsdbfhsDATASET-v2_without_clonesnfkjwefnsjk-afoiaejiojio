//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the grid size
#define GRID_SIZE 100

// Define the game of life rules
#define ALIVE 1
#define DEAD 0

// Define the grid as a 2D array
int grid[GRID_SIZE][GRID_SIZE];

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to apply the game of life rules
void update_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (grid[i][j] == ALIVE && (grid[i][j-1] == ALIVE && grid[i][j+1] == ALIVE) ||
                    (grid[i][j-1] == ALIVE && grid[i][j+1] == ALIVE && grid[i-1][j] == ALIVE)) {
                grid[i][j] = ALIVE;
            }
            // If the cell is alive and has less than two alive neighbors, die
            else if (grid[i][j] == ALIVE && grid[i][j-1] != ALIVE && grid[i][j+1] != ALIVE) {
                grid[i][j] = DEAD;
            }
            // If the cell is dead and has exactly three alive neighbors, come to life
            else if (grid[i][j] == DEAD && grid[i][j-1] == ALIVE && grid[i][j+1] == ALIVE && grid[i-1][j] == ALIVE) {
                grid[i][j] = ALIVE;
            }
            // Otherwise, do nothing
        }
    }
}

int main() {
    // Initialize the grid with random values
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() % 2) == 0 ? ALIVE : DEAD;
        }
    }

    // Run the game of life for 100 generations
    for (int i = 0; i < 100; i++) {
        update_grid();
    }

    // Print the final grid
    print_grid();

    return 0;
}