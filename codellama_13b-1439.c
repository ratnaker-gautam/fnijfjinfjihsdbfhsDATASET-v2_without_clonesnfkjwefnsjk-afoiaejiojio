//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 10

int main() {
    int grid[NUM_ROWS][NUM_COLS] = {0};
    int next_grid[NUM_ROWS][NUM_COLS] = {0};
    int i, j, sum;

    srand(time(NULL));

    // Initialize the grid with random values
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Game of Life rules
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            sum = 0;
            if (i > 0) {
                sum += grid[i-1][j];
                if (j > 0) {
                    sum += grid[i-1][j-1];
                }
                if (j < NUM_COLS-1) {
                    sum += grid[i-1][j+1];
                }
            }
            if (i < NUM_ROWS-1) {
                sum += grid[i+1][j];
                if (j > 0) {
                    sum += grid[i+1][j-1];
                }
                if (j < NUM_COLS-1) {
                    sum += grid[i+1][j+1];
                }
            }
            if (j > 0) {
                sum += grid[i][j-1];
            }
            if (j < NUM_COLS-1) {
                sum += grid[i][j+1];
            }
            if (sum == 3) {
                next_grid[i][j] = 1;
            } else if (sum == 2 && grid[i][j] == 1) {
                next_grid[i][j] = 1;
            } else {
                next_grid[i][j] = 0;
            }
        }
    }

    // Print the grid
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}