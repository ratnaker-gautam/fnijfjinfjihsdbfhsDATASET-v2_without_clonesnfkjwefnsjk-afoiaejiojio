//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define ROWS 30
#define COLS 30
#define CELLS ROWS * COLS

int main(void) {
    int i, j, k, alive_neighbors, state[CELLS];
    int neighbors[CELLS][8];
    int generation = 0;

    // Initialize the grid with random cells
    for (i = 0; i < CELLS; i++) {
        state[i] = rand() % 2;
    }

    // Print the initial grid
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d", state[i * COLS + j]);
        }
        printf("\n");
    }

    // Game of Life loop
    while (1) {
        // Calculate the number of alive neighbors for each cell
        for (i = 0; i < CELLS; i++) {
            alive_neighbors = 0;
            for (j = 0; j < 8; j++) {
                k = i + neighbors[i][j];
                if (k >= 0 && k < CELLS && state[k]) {
                    alive_neighbors++;
                }
            }
            state[i] = (state[i] && (alive_neighbors == 2 || alive_neighbors == 3)) || alive_neighbors == 3;
        }

        // Print the updated grid
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("%d", state[i * COLS + j]);
            }
            printf("\n");
        }

        // Increment the generation count
        generation++;

        // Exit the loop if the grid is stable
        if (generation > 100 && !has_changed(state, CELLS)) {
            break;
        }
    }

    return 0;
}

// Function to check if the grid has changed
int has_changed(int state[], int size) {
    for (int i = 0; i < size; i++) {
        if (state[i] != 0) {
            return 1;
        }
    }
    return 0;
}