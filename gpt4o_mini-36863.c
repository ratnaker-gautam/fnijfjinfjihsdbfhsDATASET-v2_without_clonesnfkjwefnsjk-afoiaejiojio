//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Function declarations
void initialize(char grid[HEIGHT][WIDTH]);
void display(const char grid[HEIGHT][WIDTH]);
void update(char grid[HEIGHT][WIDTH]);
int countNeighbors(const char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    initialize(grid);
    
    while (1) {
        display(grid);
        update(grid);
        usleep(200000); // Delay for 200 milliseconds
        printf("\033[H\033[J"); // Clear the terminal
    }

    return 0;
}

void initialize(char grid[HEIGHT][WIDTH]) {
    srand(time(NULL));
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Randomly assign alive or dead cells
            grid[y][x] = (rand() % 2) ? '*' : ' ';
        }
    }
}

void display(const char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == '*') {
                printf("\033[32m%c\033[0m", grid[y][x]); // Green for alive cells
            } else {
                printf("\033[37m%c\033[0m", grid[y][x]); // White for dead cells
            }
        }
        printf("\n");
    }
}

void update(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(grid, x, y);
            if (grid[y][x] == '*' && (neighbors < 2 || neighbors > 3)) {
                newGrid[y][x] = ' '; // Cell dies
            } else if (grid[y][x] == ' ' && neighbors == 3) {
                newGrid[y][x] = '*'; // Cell becomes alive
            } else {
                newGrid[y][x] = grid[y][x]; // Unchanged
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

int countNeighbors(const char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int neighborX = x + j;
            int neighborY = y + i;
            // Check boundaries
            if (neighborX >= 0 && neighborX < WIDTH && neighborY >= 0 && neighborY < HEIGHT) {
                if (grid[neighborY][neighborX] == '*') {
                    count++;
                }
            }
        }
    }
    return count;
}