//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// Define a struct to represent a cell in the game of life
typedef struct {
    int alive;    // Whether the cell is alive or not
    int born;    // Whether the cell was born in the current generation
} cell_t;

// Define an array to store all the cells
cell_t cells[WIDTH * HEIGHT];

// Define a function to generate the next generation of cells
void generate_next_generation() {
    // Loop through all the cells
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        // If the cell is alive and has two alive neighbors, keep it alive in the next generation
        if (cells[i].alive && cells[i].born && ( cells[i - 1].alive && cells[i + 1].alive ) ) {
            cells[i].alive = 1;
        } else {
            // If the cell is alive but has fewer than two alive neighbors, die in the next generation
            if (cells[i].alive && !cells[i - 1].alive && !cells[i + 1].alive) {
                cells[i].alive = 0;
            }
            // If the cell is dead and has three alive neighbors, come to life in the next generation
            else if (!cells[i].alive && cells[i - 1].alive && cells[i + 1].alive && !cells[i - 1].born && !cells[i + 1].born) {
                cells[i].alive = 1;
                cells[i].born = 1;
            }
        }
    }
}

// Define a function to draw the current generation of cells
void draw_generation() {
    // Loop through all the cells
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        // If the cell is alive, draw a dot
        if (cells[i].alive) {
            printf("O");
        } else {
            printf(".");
        }
    }
    printf("\n");
}

int main() {
    // Initialize the cells with random values
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        cells[i].alive = (rand() % 2) ? 1 : 0;
        cells[i].born = 0;
    }

    // Run the game of life for 100 generations
    for (int i = 0; i < 100; i++) {
        generate_next_generation();
        draw_generation();
    }

    return 0;
}