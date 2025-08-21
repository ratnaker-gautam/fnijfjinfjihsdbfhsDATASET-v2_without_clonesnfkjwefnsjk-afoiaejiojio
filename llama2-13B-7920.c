//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to represent a cell in the game of life
typedef struct {
    int state; // 0 for dead, 1 for alive
    int neighbors; // number of alive neighbors
} Cell;

// Function to initialize the grid with random cells
void initGrid(Cell grid[100][100], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            grid[i][j].state = rand() % 2;
            grid[i][j].neighbors = 0;
        }
    }
}

// Function to apply the game of life rules
void applyRules(Cell grid[100][100], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            // Count the number of alive neighbors
            int neighbors = 0;
            if (i - 1 >= 0 && grid[i - 1][j].state == 1) {
                neighbors++;
            }
            if (i + 1 < size && grid[i + 1][j].state == 1) {
                neighbors++;
            }
            if (j - 1 >= 0 && grid[i][j - 1].state == 1) {
                neighbors++;
            }
            if (j + 1 < size && grid[i][j + 1].state == 1) {
                neighbors++;
            }
            // Apply the rules
            if (grid[i][j].state == 0 && neighbors >= 2 && neighbors <= 3) {
                grid[i][j].state = 1; // alive cell with 2 or 3 alive neighbors survives
            } else if (grid[i][j].state == 1 && neighbors < 2 || neighbors > 3) {
                grid[i][j].state = 0; // alive cell with less than 2 or more than 3 alive neighbors dies
            }
        }
    }
}

// Function to print the final state of the grid
void printGrid(Cell grid[100][100], int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (grid[i][j].state == 1) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    int size = 100; // size of the grid
    Cell grid[100][100]; // grid to store the cells

    // Initialize the grid with random cells
    initGrid(grid, size);

    // Apply the game of life rules for 10 generations
    for (int i = 0; i < 10; i++) {
        applyRules(grid, size);
    }

    // Print the final state of the grid
    printGrid(grid, size);

    return 0;
}