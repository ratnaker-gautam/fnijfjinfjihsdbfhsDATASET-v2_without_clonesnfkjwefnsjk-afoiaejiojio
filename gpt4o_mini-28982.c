//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: modular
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
void seedRandomGrid(char grid[HEIGHT][WIDTH], float aliveProbability);

int main() {
    char grid[HEIGHT][WIDTH];
    float aliveProbability = 0.3; // Probability that a cell is initially alive

    srand(time(NULL));
    seedRandomGrid(grid, aliveProbability);
    
    for (int generation = 0; generation < 100; generation++) {
        printf("Generation: %d\n", generation);
        printGrid(grid);
        updateGrid(grid);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}

// Function to initialize the grid with dead cells.
void initializeGrid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = DEAD;
        }
    }
}

// Function to print the grid to the console.
void printGrid(char grid[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    putchar('\n');
}

// Function to update the grid to the next generation.
void updateGrid(char grid[HEIGHT][WIDTH]) {
    char newGrid[HEIGHT][WIDTH];
    initializeGrid(newGrid); // Reset new grid.

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int aliveNeighbors = countNeighbors(grid, x, y);
            if (grid[y][x] == ALIVE) {
                newGrid[y][x] = (aliveNeighbors == 2 || aliveNeighbors == 3) ? ALIVE : DEAD;
            } else {
                newGrid[y][x] = (aliveNeighbors == 3) ? ALIVE : DEAD;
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

// Function to count the alive neighbors of a given cell.
int countNeighbors(char grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if ((dx == 0 && dy == 0) || x + dx < 0 || x + dx >= WIDTH || y + dy < 0 || y + dy >= HEIGHT) {
                continue;
            }
            if (grid[y + dy][x + dx] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to seed the grid randomly based on a given probability.
void seedRandomGrid(char grid[HEIGHT][WIDTH], float aliveProbability) {
    initializeGrid(grid); // Ensure the grid is initialized to dead cells.

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if ((float)rand() / RAND_MAX < aliveProbability) {
                grid[y][x] = ALIVE;
            }
        }
    }
}