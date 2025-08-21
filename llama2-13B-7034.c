//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Define the grid size
#define GRID_SIZE 100

// Define the number of generations to run
#define GENERATIONS 50

// Define the happy functions
void happy_init(int *grid) {
    // Initialize the grid with random happy cells
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (rand() % 2 == 0) {
                grid[i * GRID_SIZE + j] = 1; // Happy cell
            } else {
                grid[i * GRID_SIZE + j] = 0; // Sad cell
            }
        }
    }
}

void happy_update(int *grid) {
    // Update the grid with happy rules
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i * GRID_SIZE + j] == 1) { // Happy cell
                if (rand() % 2 == 0) { // Reproduce
                    grid[i * GRID_SIZE + j] = 2; // Happy child
                } else { // Die of loneliness
                    grid[i * GRID_SIZE + j] = 0; // Sad cell
                }
            } else { // Sad cell
                if (rand() % 2 == 0) { // Die of sadness
                    grid[i * GRID_SIZE + j] = 0; // Sad cell
                }
            }
        }
    }
}

void happy_draw(int *grid) {
    // Draw the grid with happy colors
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i * GRID_SIZE + j] == 1) {
                printf("O"); // Happy cell
            } else if (grid[i * GRID_SIZE + j] == 2) {
                printf("X"); // Happy child
            } else {
                printf("."); // Sad cell
            }
        }
        printf("\n");
    }
}

int main() {
    // Create the grid
    int grid[GRID_SIZE][GRID_SIZE];
    happy_init(grid);

    // Run the game for generations
    for (int i = 0; i < GENERATIONS; i++) {
        happy_update(grid);
    }

    // Draw the final grid
    happy_draw(grid);

    return 0;
}