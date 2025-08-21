//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game of life rules
#define ALIVE 1
#define DEAD 0

// Define the grid size
#define GRID_SIZE 100

// Define the initial grid
int grid[GRID_SIZE][GRID_SIZE] = {
    {ALIVE, ALIVE, ALIVE, ALIVE, ALIVE, ALIVE, ALIVE, ALIVE, ALIVE, DEAD},
    {ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD},
    {ALIVE, DEAD, DEAD, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, DEAD},
    {ALIVE, DEAD, DEAD, DEAD, ALIVE, DEAD, DEAD, DEAD, DEAD, DEAD},
    {ALIVE, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, DEAD},
    {ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD},
    {ALIVE, DEAD, DEAD, ALIVE, DEAD, ALIVE, DEAD, DEAD, DEAD, DEAD},
    {ALIVE, DEAD, DEAD, DEAD, ALIVE, DEAD, DEAD, DEAD, DEAD, DEAD},
    {ALIVE, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, DEAD},
    {ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD, ALIVE, DEAD}
};

// Define the game loop
void gameLoop(int grid[GRID_SIZE][GRID_SIZE]) {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            // Check if the cell is alive and has two or three alive neighbors
            if (grid[i][j] == ALIVE && (i + 1 < GRID_SIZE && grid[i + 1][j] == ALIVE) &&
                    (i - 1 >= 0 && grid[i - 1][j] == ALIVE) &&
                    (j + 1 < GRID_SIZE && grid[i][j + 1] == ALIVE) &&
                    (j - 1 >= 0 && grid[i][j - 1] == ALIVE)) {
                // If the cell is alive and has two or three alive neighbors, leave it alive
                grid[i][j] = ALIVE;
            } else {
                // If the cell is alive and has fewer than two alive neighbors, kill it
                grid[i][j] = DEAD;
            }
        }
    }
}

// Main game function
int main() {
    srand(time(NULL));
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            // Set the cell to alive with a 50% chance
            if (rand() % 2) {
                grid[i][j] = ALIVE;
            } else {
                grid[i][j] = DEAD;
            }
        }
    }
    for (int i = 0; i < 100; i++) {
        gameLoop(grid);
    }
    // Print the final grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    return 0;
}