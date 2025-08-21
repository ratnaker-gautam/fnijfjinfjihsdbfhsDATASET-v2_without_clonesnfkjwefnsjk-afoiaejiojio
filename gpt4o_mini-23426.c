//GPT-4o-mini DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 20
#define EMPTY 0
#define FILLED 1
#define INFECTED 2

void initializeGrid(int grid[SIZE][SIZE]);
void printGrid(int grid[SIZE][SIZE]);
bool percolates(int grid[SIZE][SIZE]);
void infectGrid(int grid[SIZE][SIZE], double infectionProbability);
void randomizeGrid(int grid[SIZE][SIZE], double fillProbability);

int main() {
    srand(time(NULL)); // Seed the random number generator
    int grid[SIZE][SIZE];
    double fillProbability = 0.6;
    double infectionProbability = 0.4;
    
    printf("In a world ravaged by the apocalypse, survival depends on water.\n");
    printf("This percolation simulator explores the spread of water through a wasteland.\n\n");

    // Randomly fill the grid
    randomizeGrid(grid, fillProbability);
    printf("Initial Water Distribution:\n");
    printGrid(grid);

    // Infect the grid with water
    infectGrid(grid, infectionProbability);
    printf("\nWater After Infection Spread:\n");
    printGrid(grid);

    // Check if the grid percolates
    if (percolates(grid)) {
        printf("\nThe water has successfully percolated to the surface!\n");
    } else {
        printf("\nThe water could not reach the surface. The wasteland remains dry.\n");
    }

    return 0;
}

void initializeGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = EMPTY; // Initialize all cells as empty
        }
    }
}

void printGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == EMPTY) {
                printf(". "); // Empty cell
            } else if (grid[i][j] == FILLED) {
                printf("W "); // Filled with water
            } else {
                printf("! "); // Infected cell
            }
        }
        printf("\n");
    }
}

bool percolatesUtil(int grid[SIZE][SIZE], int visited[SIZE][SIZE], int row, int col) {
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || visited[row][col] || grid[row][col] != FILLED) {
        return false;
    }

    visited[row][col] = true; // Mark the current cell as visited

    // If we reach the bottom row, there's percolation
    if (row == SIZE - 1) {
        return true;
    }

    // Check all four directions (up, down, left, right)
    bool down = percolatesUtil(grid, visited, row + 1, col);
    bool up = percolatesUtil(grid, visited, row - 1, col);
    bool left = percolatesUtil(grid, visited, row, col - 1);
    bool right = percolatesUtil(grid, visited, row, col + 1);

    return down || up || left || right;
}

bool percolates(int grid[SIZE][SIZE]) {
    int visited[SIZE][SIZE] = { {false} }; // Initialize the visited array

    // Check for percolation from every cell in the top row
    for (int col = 0; col < SIZE; col++) {
        if (grid[0][col] == FILLED) {
            if (percolatesUtil(grid, visited, 0, col)) {
                return true; // If any path leads to the bottom, we found a percolation
            }
        }
    }

    return false; // No percolation was found
}

void infectGrid(int grid[SIZE][SIZE], double infectionProbability) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == FILLED) {
                if (((double) rand() / RAND_MAX) < infectionProbability) { // Spread water
                    grid[i][j] = INFECTED; // Change water to infected state
                }
            }
        }
    }
}

void randomizeGrid(int grid[SIZE][SIZE], double fillProbability) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (((double) rand() / RAND_MAX) < fillProbability) {
                grid[i][j] = FILLED; // Fill cell with water based on probability
            } else {
                grid[i][j] = EMPTY; // Leave cell empty
            }
        }
    }
}