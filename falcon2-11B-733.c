//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10 // define the size of the grid

int grid[N][N]; // initialize the grid as an array of size N x N with all cells initialized as 0

void initialize_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0; // initialize all cells as 0
        }
    }
}

int is_connected(int i, int j) {
    if (i < 0 || j < 0 || i >= N || j >= N || grid[i][j] == 1) { // check if the cell is out of bounds or already occupied
        return 0; // not connected
    } else {
        return 1; // connected
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    initialize_grid(); // initialize the grid

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (rand() % 2 == 0) { // randomly set a cell as 1
                grid[i][j] = 1;
            }
        }
    }

    int count = 0; // count the number of connected components
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) { // if the cell is occupied
                if (is_connected(i, j)) { // check if it is connected to other cells
                    count++; // increment the count
                }
            }
        }
    }

    printf("Number of connected components: %d\n", count);

    return 0;
}