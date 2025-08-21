//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define ALIVE 'O'
#define DEAD '.'

// Function prototypes
void initializeGrid(char grid[HEIGHT][WIDTH]);
void printGrid(char grid[HEIGHT][WIDTH]);
void updateGrid(char grid[HEIGHT][WIDTH]);
int getLiveNeighbors(char grid[HEIGHT][WIDTH], int x, int y);

int main() {
    char grid[HEIGHT][WIDTH];
    initializeGrid(grid);

    while (1) {
        printGrid(grid);
        updateGrid(grid);
        usleep(200000); // Wait for 200ms for better visibility
        printf("\033[H\033[J"); // Clear the console
    }

    return 0;
}

// Function to initialize the grid with a random configuration
void initializeGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Function to print the current state of the grid
void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("\n");
}

// Function to update the grid based on the rules of the Game of Life
void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int liveNeighbors = getLiveNeighbors(grid, i, j);

            // Apply rules of the Game of Life
            if (grid[i][j] == ALIVE) {
                newGrid[i][j] = (liveNeighbors < 2 || liveNeighbors > 3) ? DEAD : ALIVE;
            } else {
                newGrid[i][j] = (liveNeighbors == 3) ? ALIVE : DEAD;
            }
        }
    }

    // Copy the newGrid to grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = newGrid[i][j];
        }
    }
}

// Function to count the number of live neighbors surrounding a cell
int getLiveNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    // Check all eight neighbors
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the current cell
            int ni = x + i;
            int nj = y + j;

            // Wrapping around the edges
            if (ni < 0) ni = HEIGHT - 1;
            if (ni >= HEIGHT) ni = 0;
            if (nj < 0) nj = WIDTH - 1;
            if (nj >= WIDTH) nj = 0;

            if (grid[ni][nj] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}