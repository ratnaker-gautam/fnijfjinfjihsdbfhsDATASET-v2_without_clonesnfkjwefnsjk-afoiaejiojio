//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

// Function prototypes
void initializeGrid(char grid[HEIGHT][WIDTH]);
void printGrid(char grid[HEIGHT][WIDTH]);
void updateGrid(char grid[HEIGHT][WIDTH]);
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y);
void paranoidCheck(char grid[HEIGHT][WIDTH]);

int main() {
    char grid[HEIGHT][WIDTH];

    initializeGrid(grid);

    while (1) {
        printf("\nCurrent State:\n");
        printGrid(grid);
        paranoidCheck(grid);
        updateGrid(grid);
        sleep(1); // Pause for a second for better visualization
    }

    return 0;
}

void initializeGrid(char grid[HEIGHT][WIDTH]) {
    // Seed random number generator
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (rand() % 2) ? ALIVE : DEAD; // Randomly initialize to ALIVE or DEAD
        }
    }
}

void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(grid, x, y);
            // Apply the rules of Life
            if (grid[y][x] == ALIVE) {
                newGrid[y][x] = (neighbors < 2 || neighbors > 3) ? DEAD : ALIVE;
            } else {
                newGrid[y][x] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    
    // Check for differences with paranoia
    paranoidCheck(newGrid);

    // Copy new state to grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = newGrid[y][x];
        }
    }
}

int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = x + j;
            int newY = y + i;

            if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
                count += (grid[newY][newX] == ALIVE) ? 1 : 0;
            }
        }
    }
    return count;
}

void paranoidCheck(char grid[HEIGHT][WIDTH]) {
    // Paranoia! Check for some suspicious continuous alive cells
    int suspiciousCount = 0;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (grid[y][x] == ALIVE) {
                suspiciousCount++;
            }
        }
    }

    if (suspiciousCount > 30) { // Arbitrary threshold for paranoia
        printf("Warning! A suspiciously high number of active cells detected: %d\n", suspiciousCount);
    }
}