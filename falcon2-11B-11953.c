//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int grid[100][100];
    int row, col, count = 0;
    srand(time(NULL));

    // Initialize grid
    for (row = 0; row < 100; row++) {
        for (col = 0; col < 100; col++) {
            grid[row][col] = 0;
        }
    }

    // Simulate percolation process
    for (row = 0; row < 100; row++) {
        for (col = 0; col < 100; col++) {
            int neighbors = 0;
            int r1, r2, r3, r4, c1, c2, c3, c4;
            r1 = row - 1;
            r2 = row + 1;
            r3 = row;
            r4 = row + 2;
            c1 = col - 1;
            c2 = col + 1;
            c3 = col;
            c4 = col + 2;

            // Count neighbors
            if (r1 >= 0 && r1 < 100 && c1 >= 0 && c1 < 100) {
                neighbors++;
            }
            if (r2 >= 0 && r2 < 100 && c2 >= 0 && c2 < 100) {
                neighbors++;
            }
            if (r3 >= 0 && r3 < 100 && c3 >= 0 && c3 < 100) {
                neighbors++;
            }
            if (r4 >= 0 && r4 < 100 && c4 >= 0 && c4 < 100) {
                neighbors++;
            }

            if (neighbors >= 4) {
                grid[row][col] = 1;
                count++;
            }
        }
    }

    printf("Number of percolated cells: %d\n", count);

    return 0;
}