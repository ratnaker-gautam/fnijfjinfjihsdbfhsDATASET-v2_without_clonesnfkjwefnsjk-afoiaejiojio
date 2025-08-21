//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

// Function to initialize the grid with random live cells
void initializeGrid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2; // Randomly assign 0 or 1
        }
    }
}

// Function to print the grid
void printGrid(int grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 1)
                printf("■ ");
            else
                printf("□ ");
        }
        printf("\n");
    }
    printf("\n");
}

// Function to count the number of alive neighbors for a given cell
int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = (x + j + WIDTH) % WIDTH; // Wrap around
            int newY = (y + i + HEIGHT) % HEIGHT; // Wrap around
            count += grid[newY][newX];
        }
    }
    return count;
}

// Function to compute the next generation
void nextGeneration(int grid[HEIGHT][WIDTH], int newGrid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = countNeighbors(grid, x, y);
            if (grid[y][x] == 1) {
                // Rule 1 & 3: Any live cell with two or three live neighbors survives
                newGrid[y][x] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? 1 : 0;
            } else {
                // Rule 4: Any dead cell with exactly three live neighbors becomes a live cell
                newGrid[y][x] = (aliveNeighbors == 3) ? 1 : 0;
            }
        }
    }
}

// Main function
int main() {
    int grid[HEIGHT][WIDTH];
    int newGrid[HEIGHT][WIDTH];

    srand(time(NULL)); // Seed for random generation
    initializeGrid(grid);

    while (1) {
        printGrid(grid);
        nextGeneration(grid, newGrid);
        memcpy(grid, newGrid, sizeof(grid)); // Copy new grid to grid

        usleep(200000); // Sleep for 200 milliseconds
    }

    return 0;
}