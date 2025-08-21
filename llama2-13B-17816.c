//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define WINDOW_WIDTH (CELL_SIZE * 10)
#define WINDOW_HEIGHT (CELL_SIZE * 10)

// Structure to represent a cell in the game of life
typedef struct cell {
    int alive;
    int next;
} cell_t;

// Array to store all cells
cell_t cells[WINDOW_WIDTH][WINDOW_HEIGHT];

// Function to initialize the cells with a random state
void init_cells() {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            cells[i][j].alive = (rand() % 2) ? 1 : 0;
            cells[i][j].next = cells[i][j].alive;
        }
    }
}

// Function to draw the cells
void draw_cells() {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i][j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

// Function to update the cells
void update_cells() {
    int i, j;
    for (i = 0; i < WINDOW_WIDTH; i++) {
        for (j = 0; j < WINDOW_HEIGHT; j++) {
            if (cells[i][j].next == cells[i][j].alive) {
                // If the cell is alive and has two or three alive neighbors, keep it alive
                if (cells[i][j].alive && (cells[i][j].next == cells[i][j].alive) &&
                        (cells[i][j].next == cells[i][j].alive) &&
                        (cells[i][j].next == cells[i][j].alive)) {
                    cells[i][j].next = cells[i][j].alive;
                } else {
                    // If the cell is alive and has fewer than two alive neighbors, die
                    if (cells[i][j].alive && (cells[i][j].next != cells[i][j].alive)) {
                        cells[i][j].next = 0;
                    }
                }
            } else {
                // If the cell is dead and has three alive neighbors, come to life
                if (!cells[i][j].alive && (cells[i][j].next == cells[i][j].alive) &&
                        (cells[i][j].next == cells[i][j].alive) &&
                        (cells[i][j].next == cells[i][j].alive)) {
                    cells[i][j].next = cells[i][j].alive;
                }
            }
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    init_cells();
    draw_cells();
    update_cells();
    draw_cells();
    return 0;
}