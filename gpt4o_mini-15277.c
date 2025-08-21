//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

// Function prototypes
void initialize(int grid[HEIGHT][WIDTH]);
void printGrid(int grid[HEIGHT][WIDTH]);
void updateGrid(int grid[HEIGHT][WIDTH]);
int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y);
void surrealismImpacts(int grid[HEIGHT][WIDTH]);

int main() {
    int grid[HEIGHT][WIDTH];
    srand(time(NULL));

    initialize(grid);
    
    while (1) {
        surrealismImpacts(grid);
        printGrid(grid);
        updateGrid(grid);
        
        usleep(200000); // Sleep for 0.2 seconds
        printf("\e[1;1H\e[2J"); // Clear the console (works on Linux terminals)
    }
    
    return 0;
}

void initialize(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2; // 0 or 1, representing dead or alive
        }
    }
}

void printGrid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 1) {
                printf(" * "); // Alive
            } else {
                printf(" . "); // Dead
            }
        }
        printf("\n");
    }
    printf("\n");
}

void updateGrid(int grid[HEIGHT][WIDTH]) {
    int newGrid[HEIGHT][WIDTH];
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(grid, x, y);
            
            if (grid[y][x] == 1) {
                newGrid[y][x] = (neighbors == 2 || neighbors == 3) ? 1 : 0; // Alive conditions
            } else {
                newGrid[y][x] = (neighbors == 3) ? 1 : 0; // Birth condition
            }
        }
    }
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = newGrid[y][x];
        }
    }
}
    
int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int neighbors = 0;
    
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int nx = x + j, ny = y + i;
            
            if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                neighbors += grid[ny][nx]; // Sum alive neighbors
            }
        }
    }
    
    return neighbors;
}

// Function to introduce surrealist impacts
void surrealismImpacts(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 1 && rand() % 5 == 0) {
                // Occasionally, change a living cell to dead in a surreal fashion
                grid[y][x] = 0; 
            } else if (grid[y][x] == 0 && rand() % 10 == 0) {
                // Occasionally give birth to surreal logic
                grid[y][x] = 1; 
            }
        }
    }
}