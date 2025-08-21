//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define WIDTH 80
#define HEIGHT 25

// Cell states
#define DEAD 0
#define ALIVE 1

// Game rules
#define BIRTH_THRESHOLD 3
#define DEATH_THRESHOLD 4

// Grid and temporary grid
int grid[WIDTH][HEIGHT];
int tempGrid[WIDTH][HEIGHT];

// Initialize the grid with random values
void initGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Count the number of alive neighbors for a given cell
int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int neighborX = (x + i + WIDTH) % WIDTH;
            int neighborY = (y + j + HEIGHT) % HEIGHT;
            count += grid[neighborX][neighborY];
        }
    }
    return count;
}

// Update the grid based on the game rules
void updateGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int neighbors = countNeighbors(i, j);
            if (grid[i][j] == ALIVE) {
                if (neighbors < DEATH_THRESHOLD) {
                    tempGrid[i][j] = DEAD;
                }
            } else if (grid[i][j] == DEAD) {
                if (neighbors == BIRTH_THRESHOLD) {
                    tempGrid[i][j] = ALIVE;
                }
            }
        }
    }
    // Copy the temporary grid to the main grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = tempGrid[i][j];
        }
    }
}

// Print the grid to the console
void printGrid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", grid[i][j] ? '#' : ' ');
        }
        printf("\n");
    }
}

// Main game loop
int main() {
    srand(time(NULL));
    initGrid();

    while (1) {
        // Update the grid
        updateGrid();

        // Print the grid
        printGrid();

        // Sleep for a bit
        usleep(100000);  // 100 milliseconds
    }

    return 0;
}