//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define DROPS 100

int main() {
    int grid[HEIGHT][WIDTH];
    int i, j;
    int count = 0;
    int top = 0;
    int bottom = HEIGHT - 1;
    int left = 0;
    int right = WIDTH - 1;

    /* Initialize the grid */
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }

    /* Add water to the top row */
    for (j = left; j <= right; j++) {
        grid[top][j] = 1;
    }

    /* Percolate the water */
    while (count < DROPS) {
        /* Find the next empty cell */
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        while (grid[y][x]!= 0) {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }

        /* Add water to the cell */
        grid[y][x] = 1;
        count++;
    }

    /* Print the grid */
    for (i = top; i <= bottom; i++) {
        for (j = left; j <= right; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}