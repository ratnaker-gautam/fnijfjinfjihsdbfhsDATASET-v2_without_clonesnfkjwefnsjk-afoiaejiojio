//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20
#define GENERATIONS 100

void initialize(int grid[HEIGHT][WIDTH]) {
    // Create a simple initial configuration: Glider
    int glider[][2] = {{1, 2}, {2, 3}, {3, 1}, {3, 2}, {3, 3}};
    for (int i = 0; i < 5; i++) {
        grid[glider[i][0]][glider[i][1]] = 1;
    }
}

void printGrid(int grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1)
                printf("█");
            else
                printf(" ");
        }
        printf("\n");
    }
}

int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int nx = (x + i + HEIGHT) % HEIGHT; // Wrap around vertical edges
            int ny = (y + j + WIDTH) % WIDTH;   // Wrap around horizontal edges
            count += grid[nx][ny];
        }
    }
    return count;
}

void updateGrid(int grid[HEIGHT][WIDTH]) {
    int newGrid[HEIGHT][WIDTH] = {0}; // Reset new grid
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == 1) { // Alive cell
                newGrid[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else { // Dead cell
                newGrid[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }
    
    // Copy newGrid back to original grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

int main() {
    int grid[HEIGHT][WIDTH] = {0};
   
    // Initialize the grid with a couple of patterns
    initialize(grid);
    
    for (int gen = 0; gen < GENERATIONS; gen++) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Sleep for a while - 0.2 sec
    }
    
    return 0;
}