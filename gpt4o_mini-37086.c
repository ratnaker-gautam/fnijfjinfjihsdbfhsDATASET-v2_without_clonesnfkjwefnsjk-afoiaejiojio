//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep()
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 20

// Function to initialize the grid
void initializeGrid(bool grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = false; // Set all cells to dead initially
        }
    }
}

// Function to print the grid
void printGrid(bool grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x]) {
                printf("██");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

// Function to count alive neighbors
int countNeighbors(bool grid[HEIGHT][WIDTH], int y, int x) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the cell itself
            int ny = y + dy, nx = x + dx;
            if (ny >= 0 && ny < HEIGHT && nx >= 0 && nx < WIDTH && grid[ny][nx]) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the grid to the next generation
void updateGrid(bool grid[HEIGHT][WIDTH]) {
    bool newGrid[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(grid, y, x);
            if (grid[y][x]) {
                // Cell is alive
                newGrid[y][x] = (neighbors == 2 || neighbors == 3); // Survives
            } else {
                // Cell is dead
                newGrid[y][x] = (neighbors == 3); // Becomes alive
            }
        }
    }
    // Copy newGrid to grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = newGrid[y][x];
        }
    }
}

// Function to set initial state from user input
void setInitialState(bool grid[HEIGHT][WIDTH]) {
    int x, y;
    printf("Enter coordinates to activate cells (x y), -1 -1 to finish:\n");
    while (true) {
        scanf("%d %d", &x, &y);
        if (x == -1 && y == -1) break;
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
            grid[y][x] = true; // Set cell to alive
        } else {
            printf("Invalid coordinates, try again!\n");
        }
    }
}

int main() {
    bool grid[HEIGHT][WIDTH];
    initializeGrid(grid);
    setInitialState(grid);

    while (true) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Sleep for 200 milliseconds
    }
    
    return 0;
}