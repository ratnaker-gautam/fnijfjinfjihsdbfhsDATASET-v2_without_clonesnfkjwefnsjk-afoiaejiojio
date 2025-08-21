//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

// Structure to represent a cell in the game of life
typedef struct {
    int alive;   // Whether the cell is alive or not
    int next;   // The next state of the cell (for the next iteration)
} Cell;

// Function to initialize the game of life grid with random values
void initGrid(Cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = (rand() % 2) ? 1 : 0;
            grid[i][j].next = grid[i][j].alive;
        }
    }
}

// Function to iterate through the game of life grid and update the states
void updateGrid(Cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i][j].next == 1 && (grid[i][j].alive == 0 || grid[i][j].next == 0)) {
                // If the cell is alive and has two or three alive neighbors, leave it alive
                grid[i][j].next = 1;
            } else if (grid[i][j].next == 0 && (grid[i][j].alive == 1 || grid[i][j].next == 1)) {
                // If the cell is dead and has three alive neighbors, bring it to life
                grid[i][j].next = 1;
            } else {
                // If the cell is alive and has fewer than two alive neighbors, or if it's dead and has more than three alive neighbors, leave it dead
                grid[i][j].next = 0;
            }
        }
    }
}

// Function to draw the game of life grid
void drawGrid(Cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i][j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int main() {
    Cell grid[WIDTH][HEIGHT];
    initGrid(grid);

    // Set the game of life grid to be updated at a rate of 60 frames per second
    clock_t start = clock();
    while (1) {
        updateGrid(grid);
        drawGrid(grid);
        usleep(60000); // 60 frames per second
    }

    return 0;
}