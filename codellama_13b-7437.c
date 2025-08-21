//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define GENERATIONS 100

// Define the Game of Life grid
int grid[GRID_SIZE][GRID_SIZE];

// Define the rules of the Game of Life
void update_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < GRID_SIZE && j + l >= 0 && j + l < GRID_SIZE) {
                        alive_neighbors += grid[i + k][j + l];
                    }
                }
            }
            if (grid[i][j] == 1) {
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    grid[i][j] = 0;
                }
            } else {
                if (alive_neighbors == 3) {
                    grid[i][j] = 1;
                }
            }
        }
    }
}

// Print the grid
void print_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

// Initialize the grid
void init_grid(int grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

// Start the game
int main() {
    srand(time(NULL));

    // Initialize the grid
    init_grid(grid);

    // Randomly set some cells to alive
    for (int i = 0; i < GRID_SIZE * GRID_SIZE * 0.2; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        grid[x][y] = 1;
    }

    // Print the initial grid
    print_grid(grid);

    // Update the grid for each generation
    for (int i = 0; i < GENERATIONS; i++) {
        update_grid(grid);
        print_grid(grid);
    }

    return 0;
}