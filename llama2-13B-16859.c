//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a cell in the game of life
struct Cell {
    int x; // Coordinate x of the cell
    int y; // Coordinate y of the cell
    int state; // State of the cell (0 for dead, 1 for alive)
};

// Function to print the game of life grid
void printGrid(struct Cell grid[], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grid[i * size + j].state == 1) {
                printf("X ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

// Function to apply the game of life rules
void applyRules(struct Cell grid[], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            // If the cell is alive and has 2 or 3 alive neighbors, leave it alive
            if (grid[i * size + j].state == 1 &&
                    (grid[i * size + j - 1].state == 1 && grid[i * size + j + 1].state == 1) ||
                    (grid[i * size + j - size].state == 1 && grid[i * size + j + size].state == 1)) {
                grid[i * size + j].state = 1;
            }
            // If the cell is dead and has 3 alive neighbors, bring it to life
            else if (grid[i * size + j].state == 0 &&
                    (grid[i * size + j - 1].state == 1 && grid[i * size + j + 1].state == 1 && grid[i * size + j - size].state == 1 && grid[i * size + j + size].state == 1)) {
                grid[i * size + j].state = 1;
            }
            // Otherwise, leave the cell dead
            else {
                grid[i * size + j].state = 0;
            }
        }
    }
}

int main() {
    int size = 10; // Size of the grid
    struct Cell grid[size][size]; // Grid of cells

    // Initialize the grid with random values
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            grid[i][j].state = (rand() % 2) ? 1 : 0;
        }
    }

    // Print the initial grid
    printGrid(grid, size);

    // Apply the game of life rules for 10 generations
    for (int gen = 0; gen < 10; gen++) {
        applyRules(grid, size);
    }

    // Print the final grid
    printGrid(grid, size);

    return 0;
}