//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD ' '

void initializeGrid(char grid[HEIGHT][WIDTH]) {
    memset(grid, DEAD, HEIGHT * WIDTH);
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Ignore the cell itself
            int nx = (x + i + HEIGHT) % HEIGHT; // Wrap around vertically
            int ny = (y + j + WIDTH) % WIDTH;   // Wrap around horizontally
            if (grid[nx][ny] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];
    memcpy(newGrid, grid, sizeof(newGrid));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                if (neighbors < 2 || neighbors > 3) {
                    newGrid[i][j] = DEAD; // Underpopulation or Overpopulation
                }
            } else {
                if (neighbors == 3) {
                    newGrid[i][j] = ALIVE; // Reproduction
                }
            }
        }
    }
    memcpy(grid, newGrid, sizeof(newGrid));
}

int main() {
    char grid[HEIGHT][WIDTH];
    initializeGrid(grid);

    // Set initial configuration by user
    printf("Enter your initial configuration (20 lines of 40 characters with O and space):\n");
    for (int i = 0; i < HEIGHT; i++) {
        fgets(grid[i], sizeof(grid[i]), stdin);
        strtok(grid[i], "\n"); // Remove newline character
    }

    while (1) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Sleep for 200 milliseconds
        system("clear"); // Clear the screen for the next generation
    }

    return 0;
}