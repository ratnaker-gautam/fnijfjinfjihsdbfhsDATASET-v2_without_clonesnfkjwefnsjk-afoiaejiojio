//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Define a structure to represent a cell in the grid
typedef struct cell {
    int alive;  // Whether the cell is alive (1) or dead (0)
    int neighbors;  // Number of living neighbors
} cell_t;

// Define an array to store the grid of cells
cell_t grid[WIDTH][HEIGHT];

// Function to draw the grid
void draw_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].alive) {
                printf("O");  // Draw a circle for a living cell
            } else {
                printf(".");  // Draw a dot for a dead cell
            }
        }
        printf("\n");
    }
}

// Function to update the grid
void update_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Check the number of living neighbors
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) {
                        continue;  // Skip the current cell
                    }
                    if (grid[i + k][j + l].alive) {
                        neighbors++;
                    }
                }
            }
            // Update the cell's state based on the number of living neighbors
            if (neighbors < 2) {
                grid[i][j].alive = 0;  // If fewer than 2 living neighbors, die
            } else if (neighbors > 3) {
                grid[i][j].alive = 0;  // If more than 3 living neighbors, die
            } else {
                grid[i][j].alive = 1;  // If 2 or 3 living neighbors, live
            }
        }
    }
}

// Function to simulate the game of life
void game_of_life() {
    srand(time(NULL));  // Seed the random number generator
    for (int i = 0; i < 100; i++) {
        update_grid();
        draw_grid();
        printf("Generation %d\n", i);
    }
}

int main() {
    // Initialize the grid with random values
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = rand() % 2;  // Randomly set cells to alive or dead
        }
    }
    game_of_life();  // Simulate the game of life
    return 0;
}