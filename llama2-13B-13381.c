//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent a cell in the game of life
typedef struct {
    int alive;  // Whether the cell is alive or not
    int next;   // Whether the cell will be alive in the next generation
} Cell;

// Function to initialize the grid with random values
void initGrid(Cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j].alive = (rand() % 2) ? 1 : 0;
            grid[i][j].next = (rand() % 2) ? 1 : 0;
        }
    }
}

// Function to update the grid based on the current generation
void updateGrid(Cell grid[WIDTH][HEIGHT]) {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Check if the cell is alive and has two or three alive neighbors
            if (grid[i][j].alive && (grid[i][j].next || (grid[i][j - 1].alive && grid[i][j + 1].alive))) {
                // If so, keep the cell alive in the next generation
                grid[i][j].next = 1;
            } else {
                // Otherwise, the cell dies
                grid[i][j].next = 0;
            }
        }
    }
}

// Function to draw the grid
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
    for (int gen = 0; gen < 10; gen++) {
        updateGrid(grid);
        drawGrid(grid);
        printf("Generation %d\n", gen + 1);
    }
    return 0;
}