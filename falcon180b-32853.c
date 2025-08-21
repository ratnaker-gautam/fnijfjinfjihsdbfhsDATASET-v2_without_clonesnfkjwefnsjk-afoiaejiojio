//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define SQUARE(x) ((x)*(x))
#define RANDOM(min, max) (rand() % (max - min + 1) + min)

// Function to simulate percolation
void percolate(int grid[SIZE][SIZE]) {
    int i, j, k, count = 0;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 0) {
        printf("No percolation at %d steps.\n", 0);
        return;
    }
    for (k = 0; k < SIZE * SIZE; k++) {
        i = RANDOM(0, SIZE - 1);
        j = RANDOM(0, SIZE - 1);
        if (grid[i][j] == 0 && (i > 0 && grid[i - 1][j] == 1) ||
                (j > 0 && grid[i][j - 1] == 1) ||
                (i < SIZE - 1 && grid[i + 1][j] == 1) ||
                (j < SIZE - 1 && grid[i][j + 1] == 1)) {
            grid[i][j] = 1;
        }
    }
    printf("Percolation at %d steps.\n", k + 1);
}

int main() {
    int grid[SIZE][SIZE];
    int i, j, k;
    srand(time(NULL));

    // Initialize the grid with random 0s and 1s
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = RANDOM(0, 1);
        }
    }

    // Simulate percolation
    percolate(grid);

    return 0;
}