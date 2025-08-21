//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initialize(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2; // Randomly populate the grid with 0s and 1s
        }
    }
}

void printGrid(int grid[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1)
                printf("▓▓"); // Alive cell
            else
                printf("  "); // Dead cell
        }
        printf("\n");
    }
}

int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            
            int newX = (x + i + HEIGHT) % HEIGHT;
            int newY = (y + j + WIDTH) % WIDTH;
            count += grid[newX][newY];
        }
    }
    return count;
}

void updateGrid(int grid[HEIGHT][WIDTH]) {
    int newGrid[HEIGHT][WIDTH] = {0};
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == 1) {
                // Rule 1 & 3
                newGrid[i][j] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? 1 : 0;
            } else {
                // Rule 4
                newGrid[i][j] = (aliveNeighbors == 3) ? 1 : 0;
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

int main() {
    int grid[HEIGHT][WIDTH];
    srand(time(0)); // Seed for randomness
    initialize(grid);
    
    printf("Welcome to the Game of Life!\n");
    printf("Press Ctrl+C to exit the simulation.\n");
    
    while (1) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Wait for 200ms to create a nice speed
    }
    
    return 0;
}