//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Two households, both alike in dignity
int grid[10][10];

// In fair Verona, where we lay our scene
void init_grid() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            grid[i][j] = 0;
        }
    }
}

// From ancient grudge break to new mutiny
void print_grid() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Where civil blood makes civil hands unclean
void percolate() {
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (grid[i][j] == 1) {
                // If the current cell is open
                if (i > 0 && grid[i-1][j] == 1) {
                    // Check if the cell above is open
                    grid[i][j] = 2;
                }
                if (i < 9 && grid[i+1][j] == 1) {
                    // Check if the cell below is open
                    grid[i][j] = 2;
                }
                if (j > 0 && grid[i][j-1] == 1) {
                    // Check if the cell to the left is open
                    grid[i][j] = 2;
                }
                if (j < 9 && grid[i][j+1] == 1) {
                    // Check if the cell to the right is open
                    grid[i][j] = 2;
                }
            }
        }
    }
}

// These violent delights have violent ends
int main() {
    srand(time(NULL));

    init_grid();
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
            }
        }
    }

    print_grid();
    percolate();
    print_grid();

    return 0;
}