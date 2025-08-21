//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

// Function to initialize the grid
void initGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = DEAD;
        }
    }
}

// Function to display the grid
void displayGrid(char grid[HEIGHT][WIDTH]) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to count the number of alive neighbors
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = (x + i + HEIGHT) % HEIGHT; // Wrap around edges
            int newY = (y + j + WIDTH) % WIDTH;   // Wrap around edges
            if (grid[newX][newY] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to advance the grid to the next generation
void nextGeneration(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = countNeighbors(grid, i, j);
            if (grid[i][j] == ALIVE) {
                // Any live cell with 2 or 3 live neighbors survives
                if (aliveNeighbors < 2 || aliveNeighbors > 3) {
                    newGrid[i][j] = DEAD;
                } else {
                    newGrid[i][j] = ALIVE;
                }
            } else {
                // Any dead cell with exactly 3 live neighbors becomes a live cell
                if (aliveNeighbors == 3) {
                    newGrid[i][j] = ALIVE;
                } else {
                    newGrid[i][j] = DEAD;
                }
            }
        }
    }
    memcpy(grid, newGrid, sizeof(newGrid)); // Update grid to new generation
}

// Function to randomize the grid
void randomizeGrid(char grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

int main() {
    char grid[HEIGHT][WIDTH];
    srand(time(NULL)); // Seed random number generator

    initGrid(grid);
    randomizeGrid(grid);

    while (1) {
        displayGrid(grid);
        nextGeneration(grid);
        usleep(300000); // Sleep for 300 milliseconds
    }

    return 0;
}