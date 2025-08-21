//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

void initializeGrid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2; // Randomly populate grid with 0s and 1s
        }
    }
}

void printGrid(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf(grid[i][j] ? "O " : ". ");
        }
        printf("\n");
    }
    printf("\n");
}

int countNeighbors(int grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = (x + i + HEIGHT) % HEIGHT; // Wrap around the edges
            int newY = (y + j + WIDTH) % WIDTH;   // Wrap around the edges
            count += grid[newX][newY];
        }
    }
    return count;
}

void updateGrid(int grid[HEIGHT][WIDTH]) {
    int newGrid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == 1) {
                newGrid[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0; // Live cells
            } else {
                newGrid[i][j] = (neighbors == 3) ? 1 : 0; // Dead cells
            }
        }
    }

    // Copy newGrid to grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

int main() {
    int grid[HEIGHT][WIDTH];

    srand(time(NULL)); // Seed random number generator
    initializeGrid(grid);

    char choice;
    do {
        printGrid(grid);
        updateGrid(grid);
        printf("Press 's' to step to the next generation, or 'q' to quit: ");
        scanf(" %c", &choice);
        printf("\033[H\033[J"); // Clear the screen for Linux terminals
    } while (choice != 'q');

    printf("Thanks for playing!\n");
    return 0;
}