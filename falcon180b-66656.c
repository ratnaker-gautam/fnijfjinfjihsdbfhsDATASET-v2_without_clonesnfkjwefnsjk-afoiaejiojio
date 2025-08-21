//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: calm
/*
 * Percolation Simulator in C
 * Author: [Your Name]
 * Date: [Current Date]
 *
 * This program simulates a percolation process on a 2D grid.
 * The grid is initially empty, and water is poured at the top.
 * The water flows downwards until it reaches an empty cell,
 * where it stops. The program displays the final state of the grid.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20 /* size of the grid */
#define P 0.5 /* probability of a cell being open */

int grid[N][N]; /* the grid */

void init_grid(void) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            grid[i][j] = 0; /* closed */
        }
    }
}

void pour_water(int x, int y) {
    if (y >= N) {
        return; /* water reached the bottom */
    }
    if (grid[x][y] == 0) {
        grid[x][y] = 1; /* open the cell */
    }
    if (grid[x][y + 1] == 0) {
        pour_water(x, y + 1); /* flow downwards */
    }
    if (rand() % 2 == 0 && grid[x - 1][y] == 0) {
        pour_water(x - 1, y); /* flow to the left */
    }
    if (rand() % 2 == 0 && grid[x + 1][y] == 0) {
        pour_water(x + 1, y); /* flow to the right */
    }
}

void print_grid(void) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    init_grid();
    pour_water(0, 0);
    print_grid();
    return 0;
}