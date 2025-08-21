//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

// Grid size
#define WIDTH 80
#define HEIGHT 25

// States
#define DEAD 0
#define ALIVE 1

// Neighbor offsets
int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

// Grid
int grid[HEIGHT][WIDTH];

// Initialize the grid
void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }
}

// Print the grid
void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j] ? '*' : ' ');
        }
        printf("\n");
    }
    printf("\n");
}

// Update the grid
void updateGrid() {
    int newGrid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Count the number of alive neighbors
            int neighbors = 0;
            for (int k = 0; k < 8; k++) {
                int nx = (i + dx[k] + HEIGHT) % HEIGHT;
                int ny = (j + dy[k] + WIDTH) % WIDTH;
                neighbors += grid[nx][ny];
            }

            // Apply the rules of the game of life
            if (grid[i][j] == ALIVE) {
                if (neighbors == 2 || neighbors == 3) {
                    newGrid[i][j] = ALIVE;
                } else {
                    newGrid[i][j] = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    newGrid[i][j] = ALIVE;
                } else {
                    newGrid[i][j] = DEAD;
                }
            }
        }
    }

    // Copy the new grid into the old grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

// Main function
int main() {
    // Initialize the grid
    initGrid();

    // Set up the initial pattern
    grid[10][10] = ALIVE;
    grid[10][11] = ALIVE;
    grid[10][12] = ALIVE;
    grid[11][11] = ALIVE;

    // Run the game for a number of generations
    for (int i = 0; i < 100; i++) {
        // Print the grid
        printGrid();

        // Update the grid
        updateGrid();
    }

    return 0;
}