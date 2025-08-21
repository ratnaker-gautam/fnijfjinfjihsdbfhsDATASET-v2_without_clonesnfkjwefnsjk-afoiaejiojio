//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

// Structure to represent a cell in the game of life
typedef struct {
    int alive;    // Whether the cell is alive or not
    int born;    // Whether the cell was born this cycle
} cell_t;

// Function to generate a random initial state for the game of life
void init_state(cell_t *state) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            state[i * HEIGHT + j].alive = (rand() % 2) ? 1 : 0;
            state[i * HEIGHT + j].born = 0;
        }
    }
}

// Function to update the game of life for one cycle
void update_state(cell_t *state) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            // Check if the cell is alive and has two or three living neighbors
            if (state[i * HEIGHT + j].alive &&
                    state[i * HEIGHT + j - 1].alive &&
                    state[i * HEIGHT + j + 1].alive &&
                    state[i * HEIGHT + j - 2].alive &&
                    state[i * HEIGHT + j + 2].alive) {
                state[i * HEIGHT + j].born = 1;
            } else {
                state[i * HEIGHT + j].born = 0;
            }
            state[i * HEIGHT + j].alive = state[i * HEIGHT + j].born;
        }
    }
}

// Function to draw the game of life
void draw_state(cell_t *state) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (state[i * HEIGHT + j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    cell_t state[WIDTH * HEIGHT]; // Initialize the game state
    init_state(state);

    for (int i = 0; i < 100; i++) {
        update_state(state);
        draw_state(state);
        printf("Generation %d\n", i + 1);
    }

    return 0;
}