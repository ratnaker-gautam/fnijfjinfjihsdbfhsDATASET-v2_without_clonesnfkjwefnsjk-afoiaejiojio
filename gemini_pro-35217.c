//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Grid dimensions
#define GRID_WIDTH 20
#define GRID_HEIGHT 20

// Probability of a cell being open
#define OPEN_PROBABILITY 0.5

// Types of cells
enum cell_type {
    OPEN,
    CLOSED,
    FULL
};

// Grid of cells
enum cell_type grid[GRID_WIDTH][GRID_HEIGHT];

// Stack of cells to be filled
int stack[GRID_WIDTH * GRID_HEIGHT];
int stack_top = 0;

// Function to initialize the grid
void init_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            // Generate a random number between 0 and 1
            double r = (double)rand() / RAND_MAX;

            // If the random number is less than the open probability, then the cell is open
            if (r < OPEN_PROBABILITY) {
                grid[i][j] = OPEN;
            } else {
                grid[i][j] = CLOSED;
            }
        }
    }
}

// Function to print the grid
void print_grid() {
    for (int i = 0; i < GRID_WIDTH; i++) {
        for (int j = 0; j < GRID_HEIGHT; j++) {
            switch (grid[i][j]) {
                case OPEN:
                    printf(".");
                    break;
                case CLOSED:
                    printf("#");
                    break;
                case FULL:
                    printf("O");
                    break;
            }
        }
        printf("\n");
    }
}

// Function to fill a cell and its neighbors with water
void fill_cell(int x, int y) {
    // If the cell is already full, then do nothing
    if (grid[x][y] == FULL) {
        return;
    }

    // Set the cell to full
    grid[x][y] = FULL;

    // Push the cell's neighbors onto the stack
    if (x > 0) {
        stack[stack_top++] = x - 1, y;
    }
    if (x < GRID_WIDTH - 1) {
        stack[stack_top++] = x + 1, y;
    }
    if (y > 0) {
        stack[stack_top++] = x, y - 1;
    }
    if (y < GRID_HEIGHT - 1) {
        stack[stack_top++] = x, y + 1;
    }
}

// Function to simulate the percolation process
void simulate() {
    // Initialize the grid
    init_grid();

    // Fill the top row of cells with water
    for (int i = 0; i < GRID_WIDTH; i++) {
        fill_cell(i, 0);
    }

    // While there are still cells on the stack, fill them with water
    while (stack_top > 0) {
        // Pop the top cell from the stack
        int x = stack[stack_top - 1] % GRID_WIDTH;
        int y = stack[stack_top - 1] / GRID_WIDTH;
        stack_top--;

        // Fill the cell and its neighbors with water
        fill_cell(x, y);
    }

    // Print the grid
    print_grid();
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the percolation process
    simulate();

    return 0;
}