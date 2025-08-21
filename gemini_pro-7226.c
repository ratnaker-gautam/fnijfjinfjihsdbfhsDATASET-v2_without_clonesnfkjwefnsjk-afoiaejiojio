//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Constants
#define GRID_SIZE 100
#define MAX_GENERATIONS 1000

// Cell states
typedef enum {
    DEAD,
    ALIVE
} CellState;

// Grid
CellState grid[GRID_SIZE][GRID_SIZE];

// Function to initialize the grid with random values
void initialize_grid() {
    srand(time(NULL));
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() % 2 == 1) ? ALIVE : DEAD;
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf(grid[i][j] == ALIVE ? "O" : ".");
        }
        printf("\n");
    }
}

// Function to count the number of alive neighbors of a cell
int count_alive_neighbors(int x, int y) {
    int count = 0;
    for (int i = x - 1; i <= x + 1; i++) {
        for (int j = y - 1; j <= y + 1; j++) {
            if (i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE && (i != x || j != y) && grid[i][j] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the grid according to the rules of Conway's Game of Life
void update_grid() {
    CellState new_grid[GRID_SIZE][GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int count = count_alive_neighbors(i, j);
            if (grid[i][j] == ALIVE) {
                if (count < 2 || count > 3) {
                    new_grid[i][j] = DEAD;
                } else {
                    new_grid[i][j] = ALIVE;
                }
            } else {
                if (count == 3) {
                    new_grid[i][j] = ALIVE;
                } else {
                    new_grid[i][j] = DEAD;
                }
            }
        }
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Main function
int main() {
    initialize_grid();
    print_grid();
    for (int i = 0; i < MAX_GENERATIONS; i++) {
        printf("Generation %d:\n", i + 1);
        update_grid();
        print_grid();
        printf("\n");
    }
    return 0;
}