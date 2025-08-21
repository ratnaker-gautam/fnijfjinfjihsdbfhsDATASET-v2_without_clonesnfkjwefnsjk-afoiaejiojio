//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Structure to represent a cell in the game of life
typedef struct {
    int alive; // Whether the cell is alive or not
    int births; // Number of births in the cell
    int deaths; // Number of deaths in the cell
} cell_t;

// Array to store the cells
cell_t cells[WIDTH * HEIGHT];

// Function to initialize the cells
void init_cells() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            cells[i * HEIGHT + j].alive = (rand() % 2) == 0;
            cells[i * HEIGHT + j].births = 0;
            cells[i * HEIGHT + j].deaths = 0;
        }
    }
}

// Function to update the cells
void update_cells() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Update the cell based on its current state
            if (cells[i * HEIGHT + j].alive) {
                if (cells[i * HEIGHT + j].births == 0 && cells[i * HEIGHT + j].deaths == 0) {
                    // If the cell is alive and has no births or deaths, increment its births
                    cells[i * HEIGHT + j].births++;
                } else if (cells[i * HEIGHT + j].births > 0) {
                    // If the cell is alive and has births, decrease its deaths
                    cells[i * HEIGHT + j].deaths -= cells[i * HEIGHT + j].births;
                    cells[i * HEIGHT + j].births = 0;
                }
            } else {
                // If the cell is dead, increment its deaths
                cells[i * HEIGHT + j].deaths++;
            }
        }
    }
}

// Function to print the cells
void print_cells() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", cells[i * HEIGHT + j].alive);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    init_cells();

    for (int generation = 0; generation < 100; generation++) {
        update_cells();
        print_cells();
    }

    return 0;
}