//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent a cell in the grid
typedef struct {
    int alive; // Whether the cell is alive or not
    int next;  // The next state of the cell (dead or alive)
} Cell;

// Function to initialize the grid with random values
void initGrid(Cell grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = (rand() % 2) == 0;
            grid[i][j].next = grid[i][j].alive;
        }
    }
}

// Function to apply the Game of Life rules
void applyRules(Cell grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Check if the cell is alive and has two or three alive neighbors
            if (grid[i][j].alive && (grid[i][j].next == 1 || grid[i][j].next == 2) &&
                    (grid[i][j].next == 1 && grid[i][j - 1].alive) ||
                    (grid[i][j].next == 2 && grid[i][j + 1].alive) ||
                    (grid[i][j].next == 1 && grid[i - 1][j].alive) ||
                    (grid[i][j].next == 2 && grid[i + 1][j].alive)) {
                // If the cell is alive and has two or three alive neighbors, leave it alive
                grid[i][j].next = grid[i][j].alive;
            } else {
                // If the cell is alive and has less than two alive neighbors, die
                grid[i][j].next = 0;
            }
        }
    }
}

// Main function
int main() {
    // Initialize the grid with random values
    Cell grid[WIDTH][HEIGHT];
    initGrid(grid);

    // Apply the Game of Life rules for 100 generations
    for (int i = 0; i < 100; i++) {
        applyRules(grid);
    }

    // Print the final state of the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
    return 0;
}