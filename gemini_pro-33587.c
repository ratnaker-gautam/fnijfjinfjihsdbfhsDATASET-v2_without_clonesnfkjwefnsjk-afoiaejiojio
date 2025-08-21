//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define GRID_SIZE 100
#define NEIGHBOR_COUNT 8
#define GENERATIONS 100

// Global game grid
int grid[GRID_SIZE][GRID_SIZE];
// Global mutex
pthread_mutex_t mtx;

// Function to check if a cell is alive
int isAlive(int x, int y) {
    return grid[x][y] != 0;
}

// Function to count the number of alive neighbors of a cell
int countNeighbors(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE && !(i == x && j == y)) {
                count += isAlive(i, j);
            }
        }
    }
    return count;
}

// Function to apply the rules of the game to a cell
void applyRules(int x, int y) {
    int neighbors = countNeighbors(x, y);
    if (isAlive(x, y)) {
        // If the cell is alive, it stays alive if it has 2 or 3 neighbors
        if (neighbors == 2 || neighbors == 3) {
            grid[x][y] = 1;
        } else {
            grid[x][y] = 0; // Otherwise, it dies
        }
    } else {
        // If the cell is dead, it becomes alive if it has exactly 3 neighbors
        if (neighbors == 3) {
            grid[x][y] = 1;
        }
    }
}

// Function to print the game grid
void printGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to run the game of life for a given number of generations
void runGame(int generations) {
    for (int g = 0; g < generations; g++) {
        // Apply the rules of the game to each cell in the grid
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                applyRules(i, j);
            }
        }
        pthread_mutex_lock(&mtx);
        printGrid();
        pthread_mutex_unlock(&mtx);
    }
}

// Function to initialize the game grid with random values
void initGrid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

int main() {
    // Initialize the game grid
    srand(time(NULL));
    initGrid();

    // Run the game of life for a given number of generations
    pthread_mutex_init(&mtx, NULL);
    runGame(GENERATIONS);
    pthread_mutex_destroy(&mtx);
    return 0;
}