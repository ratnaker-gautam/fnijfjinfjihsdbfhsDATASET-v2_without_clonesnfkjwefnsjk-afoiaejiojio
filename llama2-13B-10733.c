//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 20)

// Structure to represent a cell
typedef struct {
    int alive;
} cell_t;

// Array to store all cells
cell_t cells[WINDOW_WIDTH][WINDOW_HEIGHT];

// Function to draw the grid
void draw_grid(void) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i][j].alive) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to update the cells
void update_cells(void) {
    int i, j;

    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            // If the cell is alive and has two alive neighbors, keep it alive
            if (cells[i][j].alive && cells[i][j - 1].alive && cells[i][j + 1].alive) {
                cells[i][j].alive = 1;
            } else {
                // If the cell is alive and has fewer than two alive neighbors, die
                if (cells[i][j].alive && (cells[i][j - 1].alive || cells[i][j + 1].alive) < 2) {
                    cells[i][j].alive = 0;
                }
            }
        }
    }
}

// Main function
int main(void) {
    int i, j;

    // Initialize the cells
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            cells[i][j].alive = rand() % 2;
        }
    }

    // Draw the initial grid
    draw_grid();

    // Update the cells for a certain number of generations
    for (int generation = 0; generation < 100; generation++) {
        update_cells();
        draw_grid();

        // Wait for some time to simulate the passing of time
        sleep(1);
    }

    return 0;
}