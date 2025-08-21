//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

// Define the size of the grid
#define WIDTH 20
#define HEIGHT 20

// Function prototypes
void initializeGrid(bool grid[HEIGHT][WIDTH]);
void printGrid(bool grid[HEIGHT][WIDTH]);
void updateGrid(bool grid[HEIGHT][WIDTH]);
int countNeighbors(bool grid[HEIGHT][WIDTH], int x, int y);

// Main function
int main() {
    bool grid[HEIGHT][WIDTH];
    initializeGrid(grid);

    while (true) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Sleep for 200 milliseconds
        system("clear"); // Clear the screen for better visualization
    }
    
    return 0;
}

// Initialize the grid randomly
void initializeGrid(bool grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2; // Randomly set each cell to alive (1) or dead (0)
        }
    }
}

// Print the grid
void printGrid(bool grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x]) {
                printf("█"); // Alive cell
            } else {
                printf(" "); // Dead cell
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Update the grid based on the rules of the Game of Life
void updateGrid(bool grid[HEIGHT][WIDTH]) {
    bool newGrid[HEIGHT][WIDTH]; // New grid to hold the updated state

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(grid, x, y);
            
            // Apply the rules of the Game of Life
            if (grid[y][x]) { // Cell is alive
                newGrid[y][x] = (neighbors == 2 || neighbors == 3); // Survives
            } else { // Cell is dead
                newGrid[y][x] = (neighbors == 3); // Becomes alive
            }
        }
    }

    // Copy the new grid back to the original grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = newGrid[y][x];
        }
    }
}

// Count the number of alive neighbors
int countNeighbors(bool grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;

    // Check all 8 possible neighbors
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int newX = x + dx;
            int newY = y + dy;

            // Check boundary conditions
            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                count += grid[newY][newX];
            }
        }
    }

    return count;
}