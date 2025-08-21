//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ALIVE 'O'
#define DEAD '.'
#define WIDTH 40
#define HEIGHT 20

char grid[HEIGHT][WIDTH];
char nextGrid[HEIGHT][WIDTH];

// Function to initialize the grid with random alive or dead cells
void initializeGrid() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

// Function to print the current state of the grid
void printGrid() {
    system("clear"); // Clear the screen for better visualization
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to count the neighbors of a cell
int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            if (i == 0 && j == 0) continue; // Skip the cell itself
            int newX = x + i;
            int newY = y + j;
            // Wrap around the grid edges
            if (newX < 0) newX += HEIGHT;
            if (newX >= HEIGHT) newX -= HEIGHT;
            if (newY < 0) newY += WIDTH;
            if (newY >= WIDTH) newY -= WIDTH;
            if (grid[newX][newY] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to compute the next generation
void computeNextGeneration() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            int neighbors = countNeighbors(i, j);
            if (grid[i][j] == ALIVE) {
                // Rule 1 or Rule 3
                if (neighbors < 2 || neighbors > 3) {
                    nextGrid[i][j] = DEAD;
                } else {
                    nextGrid[i][j] = ALIVE;
                }
            } else {
                // Rule 4
                if (neighbors == 3) {
                    nextGrid[i][j] = ALIVE;
                } else {
                    nextGrid[i][j] = DEAD;
                }
            }
        }
    }
    // Copy the next generation to the current grid
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = nextGrid[i][j];
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initializeGrid();

    while (1) {
        printGrid();
        computeNextGeneration();
        usleep(200000); // Pause to slow down the simulation
    }

    return 0;
}