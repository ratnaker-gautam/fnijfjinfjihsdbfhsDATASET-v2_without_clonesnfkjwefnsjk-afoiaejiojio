//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Grid dimensions
#define WIDTH 80
#define HEIGHT 25

// Number of generations to simulate
#define GENERATIONS 100

// Initialize the grid with random values
void init_grid(bool grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

// Count the number of alive neighbors of a cell
int count_neighbors(bool grid[HEIGHT][WIDTH], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            if (x + i >= 0 && x + i < HEIGHT && y + j >= 0 && y + j < WIDTH && grid[x + i][y + j]) {
                count++;
            }
        }
    }
    return count;
}

// Update the grid according to the rules of the Game of Life
void update_grid(bool grid[HEIGHT][WIDTH]) {
    bool new_grid[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j]) {
                // Alive cell
                if (neighbors == 2 || neighbors == 3) {
                    new_grid[i][j] = true; // Cell survives
                } else {
                    new_grid[i][j] = false; // Cell dies
                }
            } else {
                // Dead cell
                if (neighbors == 3) {
                    new_grid[i][j] = true; // Cell is born
                } else {
                    new_grid[i][j] = false; // Cell remains dead
                }
            }
        }
    }
    // Copy the new grid to the old grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

// Print the grid to the console
void print_grid(bool grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j] ? '*' : ' ');
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    // Initialize the grid
    bool grid[HEIGHT][WIDTH];
    init_grid(grid);

    // Simulate the Game of Life
    for (int i = 0; i < GENERATIONS; i++) {
        print_grid(grid);
        update_grid(grid);
    }

    return 0;
}