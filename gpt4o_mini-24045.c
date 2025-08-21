//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

// Function prototypes
void initializeGrid(int grid[HEIGHT][WIDTH]);
void displayGrid(int grid[HEIGHT][WIDTH]);
void updateGrid(int grid[HEIGHT][WIDTH]);
int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y);

int main() {
    int grid[HEIGHT][WIDTH];
    
    initializeGrid(grid);
    
    while (1) {
        displayGrid(grid);
        updateGrid(grid);
        usleep(200000);  // Update every 200 milliseconds
        printf("\e[H\e[2J"); // Clear the console (for Linux)
    }
    
    return 0;
}

// Function to initialize the grid with a simple pattern
void initializeGrid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0; // All cells are initially dead
        }
    }
    // Example of a glider pattern
    grid[1][2] = 1;
    grid[2][3] = 1;
    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;
}

// Function to display the grid
void displayGrid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j]) {
                printf("█ "); // Live cell
            } else {
                printf("  "); // Dead cell
            }
        }
        printf("\n");
    }
}

// Function to update the grid for the next generation
void updateGrid(int grid[HEIGHT][WIDTH]) {
    int newGrid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = countNeighbors(grid, i, j);

            // Rules of Game of Life
            if (grid[i][j] == 1) {
                newGrid[i][j] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? 1 : 0;
            } else {
                newGrid[i][j] = (aliveNeighbors == 3) ? 1 : 0;
            }
        }
    }

    // Copy new grid to the original grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

// Function to count alive neighbors
int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = x + i;
            int newY = y + j;
            // Check boundaries
            if (newX >= 0 && newX < HEIGHT && newY >= 0 && newY < WIDTH) {
                count += grid[newX][newY];
            }
        }
    }
    return count;
}