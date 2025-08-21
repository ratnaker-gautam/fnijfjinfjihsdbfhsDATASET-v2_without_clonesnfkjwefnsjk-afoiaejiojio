//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Compile-time options
#define WIDTH 80
#define HEIGHT 25
#define GENERATIONS 100
#define ALIVE_CHAR '*'
#define DEAD_CHAR ' '
#define ALIVE_THRESHOLD 3
#define RANDOM_SEED 42

// Function prototypes
void init_grid(char grid[][WIDTH]);
void print_grid(char grid[][WIDTH]);
void update_grid(char grid[][WIDTH]);
int count_neighbors(char grid[][WIDTH], int x, int y);

// Main function
int main() {
    // Initialize the random number generator
    srand(RANDOM_SEED);

    // Create the grid
    char grid[HEIGHT][WIDTH];

    // Initialize the grid
    init_grid(grid);

    // Print the initial grid
    print_grid(grid);

    // Update the grid GENERATIONS times
    for (int i = 0; i < GENERATIONS; i++) {
        update_grid(grid);
        print_grid(grid);
    }

    return 0;
}

// Initialize the grid
void init_grid(char grid[][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Randomly set each cell to alive or dead
            grid[i][j] = (rand() % 2) ? ALIVE_CHAR : DEAD_CHAR;
        }
    }
}

// Print the grid
void print_grid(char grid[][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Update the grid
void update_grid(char grid[][WIDTH]) {
    // Create a temporary grid to store the updated values
    char temp_grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of alive neighbors
            int neighbors = count_neighbors(grid, i, j);

            // Update the cell based on the number of alive neighbors
            if (grid[i][j] == ALIVE_CHAR) {
                if (neighbors < 2 || neighbors > 3) {
                    temp_grid[i][j] = DEAD_CHAR;
                } else {
                    temp_grid[i][j] = ALIVE_CHAR;
                }
            } else {
                if (neighbors == ALIVE_THRESHOLD) {
                    temp_grid[i][j] = ALIVE_CHAR;
                } else {
                    temp_grid[i][j] = DEAD_CHAR;
                }
            }
        }
    }

    // Copy the temporary grid to the main grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = temp_grid[i][j];
        }
    }
}

// Count the number of alive neighbors
int count_neighbors(char grid[][WIDTH], int x, int y) {
    int count = 0;

    // Check the cells around the given cell
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            // Skip the cell itself
            if (i == x && j == y) {
                continue;
            }

            // Check if the cell is within the grid
            if (i >= 0 && i < HEIGHT && j >= 0 && j < WIDTH) {
                // Check if the cell is alive
                if (grid[i][j] == ALIVE_CHAR) {
                    count++;
                }
            }
        }
    }

    return count;
}