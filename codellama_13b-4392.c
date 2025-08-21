//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ITERATIONS 1000
#define TRUE 1
#define FALSE 0

typedef struct {
    int row;
    int col;
} coordinate_t;

void print_grid(int grid[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%c", (grid[i][j] == TRUE ? 'X' : ' '));
        }
        printf("\n");
    }
}

int main() {
    int grid[5][5] = {
        {FALSE, FALSE, FALSE, FALSE, FALSE},
        {FALSE, FALSE, FALSE, FALSE, FALSE},
        {FALSE, FALSE, FALSE, FALSE, FALSE},
        {FALSE, FALSE, FALSE, FALSE, FALSE},
        {FALSE, FALSE, FALSE, FALSE, FALSE}
    };

    // Initialize random seed
    srand(time(NULL));

    // Randomly place the two couples on the grid
    coordinate_t romeo_coord = {rand() % 5, rand() % 5};
    coordinate_t juliet_coord = {rand() % 5, rand() % 5};

    // Assign the couples to their respective positions on the grid
    grid[romeo_coord.row][romeo_coord.col] = TRUE;
    grid[juliet_coord.row][juliet_coord.col] = TRUE;

    // Print the initial grid state
    print_grid(grid);

    // Loop through the iterations and simulate the percolation process
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        // Choose a random cell to check for percolation
        int row = rand() % 5;
        int col = rand() % 5;

        // If the cell is already occupied, skip it
        if (grid[row][col] == TRUE) {
            continue;
        }

        // Check if the cell is connected to the couples' positions
        if (grid[romeo_coord.row][romeo_coord.col] == TRUE && grid[juliet_coord.row][juliet_coord.col] == TRUE) {
            // If the cell is connected, set it to occupied
            grid[row][col] = TRUE;
        }
    }

    // Print the final grid state
    print_grid(grid);

    return 0;
}