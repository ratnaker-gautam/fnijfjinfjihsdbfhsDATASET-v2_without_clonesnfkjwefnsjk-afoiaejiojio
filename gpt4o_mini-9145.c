//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

// Function prototypes
void initialize(char grid[HEIGHT][WIDTH]);
void printGrid(char grid[HEIGHT][WIDTH]);
void updateGrid(char grid[HEIGHT][WIDTH]);
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    
    initialize(grid);
    
    printf("Welcome to the Game of Life!\n");
    printf("Press Ctrl+C to exit at any time.\n");
    
    while (1) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Sleep for 200 milliseconds for visualization
        printf("\033[H\033[J"); // Clear screen on each step (ANSI escape code)
    }
    
    return 0;
}

// Initialize the grid with a predefined pattern
void initialize(char grid[HEIGHT][WIDTH]) {
    memset(grid, DEAD, sizeof(char) * HEIGHT * WIDTH); // Fill the grid with dead cells
    
    // Creating a glider pattern
    grid[1][2] = ALIVE; 
    grid[2][3] = ALIVE; 
    grid[3][1] = ALIVE; 
    grid[3][2] = ALIVE; 
    grid[3][3] = ALIVE; 
}

// Print the current state of the grid
void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

// Update the grid based on the rules of the Game of Life
void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];
    memcpy(newGrid, grid, sizeof(char) * HEIGHT * WIDTH); // Copy the current grid
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = countNeighbors(grid, x, y);
            if (grid[y][x] == ALIVE) {
                // Any live cell with fewer than two live neighbors dies
                // Any live cell with two or three live neighbors lives on
                // Any live cell with more than three live neighbors dies
                newGrid[y][x] = (aliveNeighbors < 2 || aliveNeighbors > 3) ? DEAD : ALIVE;
            } else {
                // Any dead cell with exactly three live neighbors becomes a live cell
                newGrid[y][x] = (aliveNeighbors == 3) ? ALIVE : DEAD;
            }
        }
    }

    memcpy(grid, newGrid, sizeof(char) * HEIGHT * WIDTH); // Update the grid
}

// Count the number of neighboring live cells
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;
            // Check for bounds
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                if (grid[ny][nx] == ALIVE) {
                    count++;
                }
            }
        }
    }
    return count;
}