//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent a cell in the game of life
struct Cell {
    int state; // 0 for dead, 1 for alive
    int nextState; // The next state of the cell (initialized to the current state)
};

// Function to update the state of all cells in the grid
void updateCells(struct Cell *grid, int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            // If the cell is alive and has two or three alive neighbors, keep it alive
            if (grid[i * height + j].state == 1 &&
                    (grid[i * height + j].nextState = (grid[i * height + j].state == 1 && grid[i * height + j - 1].state == 1 && grid[i * height + j + 1].state == 1) ||
                     (grid[i * height + j].state == 1 && grid[i * height + j - 1].state == 1 && grid[i * height + j + 1].state == 0))) {
                grid[i * height + j].state = 1;
            } else {
                grid[i * height + j].state = 0;
            }
        }
    }
}

// Function to draw the grid
void drawGrid(struct Cell *grid, int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            if (grid[i * height + j].state == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Initialize the grid with random values
    struct Cell grid[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].state = rand() % 2;
            grid[i][j].nextState = grid[i][j].state;
        }
    }

    // Run the game of life for 100 generations
    for (int i = 0; i < 100; i++) {
        updateCells(grid, WIDTH, HEIGHT);
        drawGrid(grid, WIDTH, HEIGHT);
    }

    return 0;
}