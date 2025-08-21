//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Alan Turing
/*
 * A Game of Life implementation in C, following Alan Turing's style
 *
 * Author: [Your Name]
 * Date: [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the grid size
#define GRID_SIZE 10

// Define the number of generations to simulate
#define NUM_GENERATIONS 10

// Define the initial grid state
char initial_grid[GRID_SIZE][GRID_SIZE] = {
    "************",
    "*         *",
    "*   *   *",
    "*   *   *",
    "*   *   *",
    "*         *",
    "*         *",
    "*         *",
    "*         *",
    "************"
};

// Define the next grid state
char next_grid[GRID_SIZE][GRID_SIZE];

// Function to count the number of live neighbors
int count_neighbors(char grid[GRID_SIZE][GRID_SIZE], int row, int col) {
    int count = 0;
    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            if (i >= 0 && i < GRID_SIZE && j >= 0 && j < GRID_SIZE) {
                if (grid[i][j] == '*') {
                    count++;
                }
            }
        }
    }
    return count;
}

// Function to update the grid state
void update_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int num_neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] == '*') {
                if (num_neighbors < 2 || num_neighbors > 3) {
                    next_grid[i][j] = '.';
                } else {
                    next_grid[i][j] = '*';
                }
            } else {
                if (num_neighbors == 3) {
                    next_grid[i][j] = '*';
                } else {
                    next_grid[i][j] = '.';
                }
            }
        }
    }
}

// Function to print the grid state
void print_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    // Initialize the grid state
    memcpy(next_grid, initial_grid, sizeof(initial_grid));

    // Print the initial grid state
    print_grid(initial_grid);

    // Update the grid state for each generation
    for (int i = 0; i < NUM_GENERATIONS; i++) {
        update_grid(next_grid);
        memcpy(initial_grid, next_grid, sizeof(next_grid));
        print_grid(initial_grid);
    }

    return 0;
}