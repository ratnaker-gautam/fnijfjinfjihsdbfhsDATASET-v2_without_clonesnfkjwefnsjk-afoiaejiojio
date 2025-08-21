//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

void initializeGrid(int grid[HEIGHT][WIDTH]);
void displayGrid(int grid[HEIGHT][WIDTH]);
void updateGrid(int grid[HEIGHT][WIDTH], int newGrid[HEIGHT][WIDTH]);
int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y);

int main() {
    int grid[HEIGHT][WIDTH];
    int newGrid[HEIGHT][WIDTH];
    int generations = 100;

    // Initialize the grid
    initializeGrid(grid);

    for (int g = 0; g < generations; g++) {
        // Display the grid
        displayGrid(grid);
        printf("\nGeneration: %d\n", g + 1);
        usleep(200000); // Sleep for 0.2 seconds
        
        // Update the grid based on the rules of Game of Life
        updateGrid(grid, newGrid);
        
        // Swap the grids
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                grid[y][x] = newGrid[y][x];
            }
        }
    }

    return 0;
}

void initializeGrid(int grid[HEIGHT][WIDTH]) {
    // Random initialization of the grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2; // Randomly set cells to alive (1) or dead (0)
        }
    }
}

void displayGrid(int grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 1) {
                printf("⬜ "); // Represent alive cells
            } else {
                printf("⬛ "); // Represent dead cells
            }
        }
        printf("\n");
    }
}

void updateGrid(int grid[HEIGHT][WIDTH], int newGrid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = countNeighbors(grid, x, y);
            
            if (grid[y][x] == 1) {
                // Any live cell with two or three live neighbors survives
                newGrid[y][x] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? 1 : 0;
            } else {
                // Any dead cell with exactly three live neighbors becomes a live cell
                newGrid[y][x] = (aliveNeighbors == 3) ? 1 : 0;
            }
        }
    }
}

int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue; // Skip the cell itself
            int nx = x + dx;
            int ny = y + dy;
            // Check for boundaries
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                count += grid[ny][nx];
            }
        }
    }
    return count;
}