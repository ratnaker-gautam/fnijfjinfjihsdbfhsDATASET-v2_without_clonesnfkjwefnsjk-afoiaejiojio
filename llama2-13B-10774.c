//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent a cell in the grid
typedef struct {
    int alive;  // Whether the cell is alive or not
    int born;   // Whether the cell was born in the current generation
    int dead;  // Whether the cell died in the current generation
} Cell;

// Function to generate a random initial state for the grid
void init_grid(Cell grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = (rand() % 2) ? 1 : 0;
            grid[i][j].born = 0;
            grid[i][j].dead = 0;
        }
    }
}

// Function to iterate through the grid and update the state of each cell
void update_grid(Cell grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // If the cell is alive and has two or three alive neighbors, leave it alive
            if (grid[i][j].alive && (grid[i][j].born || grid[i][j].dead)) {
                grid[i][j].alive = 1;
            }
            // If the cell is alive and has fewer than two alive neighbors, die
            else if (grid[i][j].alive && !(grid[i][j].born && grid[i][j].dead)) {
                grid[i][j].alive = 0;
            }
            // If the cell is dead and has exactly three alive neighbors, be born
            else if (!grid[i][j].alive && grid[i][j].born && grid[i][j].dead) {
                grid[i][j].alive = 1;
            }
            // Otherwise, do nothing
        }
    }
}

// Function to print the state of the grid
void print_grid(Cell grid[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", grid[i][j].alive);
        }
        printf("\n");
    }
}

int main() {
    Cell grid[WIDTH][HEIGHT];
    init_grid(grid);

    for (int generations = 0; generations < 100; generations++) {
        update_grid(grid);
        print_grid(grid);

        // Simulate the passage of time
        sleep(1);
    }

    return 0;
}