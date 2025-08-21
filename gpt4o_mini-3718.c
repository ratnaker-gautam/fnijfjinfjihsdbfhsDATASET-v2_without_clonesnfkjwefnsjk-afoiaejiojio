//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void initialize(int grid[HEIGHT][WIDTH]);
void printGrid(int grid[HEIGHT][WIDTH]);
void update(int grid[HEIGHT][WIDTH]);
int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y);

int main() {
    int grid[HEIGHT][WIDTH];
    srand(time(NULL));
    
    // Surprise! Start with a random configuration if user doesn't initialize!
    printf("Welcome to the Surprising Game of Life!\n");
    printf("Press 'Enter' to start with a random configuration or type a pattern:\n");

    // Initialize with random values or user-defined
    char input[100];
    fgets(input, sizeof(input), stdin);

    if (input[0] == '\n') {
        initialize(grid);
    } else {
        // Super simple user pattern input for the sake of fun!
        for (int i = 0; i < HEIGHT; ++i) {
            for (int j = 0; j < WIDTH; ++j) {
                // Sets cells based on user input; assumes a format of '1' for alive and '0' for dead
                if (i < 4 && j < 4) {
                    grid[i][j] = input[i*5 + j] == '1' ? 1 : 0; // Simple 4x4 grid example
                } else {
                    grid[i][j] = 0; // Dead by default
                }
            }
        }
    }

    while (1) {
        printGrid(grid);
        update(grid);
        usleep(200000); // Sleep for 200ms to see the changes
    }

    return 0;
}

void initialize(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2; // Randomly set cells to alive or dead
        }
    }
}

void printGrid(int grid[HEIGHT][WIDTH]) {
    system("clear"); // Clear the terminal for the next generation display
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%s", grid[i][j] ? "■" : "□"); // Using symbols for better visual representation
        }
        printf("\n");
    }
    printf("Press Ctrl+C to exit...\n");
}

void update(int grid[HEIGHT][WIDTH]) {
    int newGrid[HEIGHT][WIDTH] = {0}; // Create a new grid for the next generation
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == 1) {
                newGrid[i][j] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? 1 : 0; // Rules for live cells
            } else {
                newGrid[i][j] = (aliveNeighbors == 3) ? 1 : 0; // Rules for dead cells to become alive
            }
        }
    }
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j]; // Update the grid for the next iteration
        }
    }
}

int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue; // Skip self
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < HEIGHT && ny >= 0 && ny < WIDTH) {
                count += grid[nx][ny]; // Count alive neighbors
            }
        }
    }
    return count;
}