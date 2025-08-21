//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 20

// Function prototypes
void initialize(int grid[HEIGHT][WIDTH]);
void printGrid(int grid[HEIGHT][WIDTH]);
void updateGrid(int grid[HEIGHT][WIDTH]);
int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y);

int main() {
    int grid[HEIGHT][WIDTH];
    
    initialize(grid);

    while (1) {
        printf("\033[H\033[J"); // Clear screen
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Sleep for 200 ms
    }
    
    return 0;
}

void initialize(int grid[HEIGHT][WIDTH]) {
    srand(time(NULL)); // Seed random number generator
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = rand() % 2; // Randomly place live(1) or dead(0) cells
        }
    }
}

void printGrid(int grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == 1) {
                // Live cell
                printf("⬤ "); // Unicode for live cell
            } else {
                // Dead cell
                printf("⬤ "); // Placeholder dead cell
            }
        }
        printf("\n");
    }
    printf("Press Ctrl+C to exit the simulation...\n");
}

void updateGrid(int grid[HEIGHT][WIDTH]) {
    int newGrid[HEIGHT][WIDTH] = {0}; // Temporary grid for updates

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(grid, x, y);

            // Applying rules of the Game of Life
            if (grid[y][x] == 1) {
                if (neighbors < 2 || neighbors > 3) {
                    newGrid[y][x] = 0; // Cell dies
                } else {
                    newGrid[y][x] = 1; // Cell lives
                }
            } else {
                if (neighbors == 3) {
                    newGrid[y][x] = 1; // Cell becomes alive
                }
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

int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue; // Skip the cell itself
            
            int nx = x + dx;
            int ny = y + dy;

            // Wrap around logic to account for edges
            if (nx < 0) nx = WIDTH - 1;
            if (nx >= WIDTH) nx = 0;
            if (ny < 0) ny = HEIGHT - 1;
            if (ny >= HEIGHT) ny = 0;

            count += grid[ny][nx];
        }
    }

    return count;
}