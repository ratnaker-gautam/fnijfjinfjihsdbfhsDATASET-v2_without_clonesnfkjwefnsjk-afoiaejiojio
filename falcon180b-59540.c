//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000
#define PROB 0.5

int main() {
    int i, j, k, count = 0;
    int grid[SIZE][SIZE];
    int top[SIZE][SIZE];
    int bottom[SIZE][SIZE];

    // Initialize the grid with walls
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 1;
            top[i][j] = 1;
            bottom[i][j] = 1;
        }
    }

    // Open up the top row
    for (j = 0; j < SIZE; j++) {
        grid[0][j] = 0;
        top[0][j] = 0;
    }

    // Randomly open up some sites
    for (k = 0; k < DROPS; k++) {
        i = rand() % SIZE;
        j = rand() % SIZE;
        if (grid[i][j] == 1) {
            grid[i][j] = 0;
            top[i][j] = 0;
            bottom[i][j] = 0;
        }
    }

    // Percolate the water
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0 && top[i][j] == 1) {
                count++;
                grid[i][j] = 1;
                top[i][j] = 0;
                bottom[i][j] = 1;
            }
            if (grid[i][j] == 0 && bottom[i][j] == 1) {
                count++;
                grid[i][j] = 1;
                top[i][j] = 1;
                bottom[i][j] = 0;
            }
        }
    }

    // Print the grid
    printf("Grid:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Print the result
    printf("Result: %d drops percolated\n", count);

    return 0;
}