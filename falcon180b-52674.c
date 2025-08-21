//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

int grid[ROWS][COLS]; // Initialize the grid with 0s
int numDrops = 0; // Initialize the number of drops to 0

void init() {
    srand(time(NULL)); // Seed the random number generator with the current time
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0; // Set all cells to 0 (empty)
        }
    }
}

void drop() {
    int r = rand() % ROWS; // Randomly choose a row
    int c = rand() % COLS; // Randomly choose a column
    if (grid[r][c] == 0) { // If the cell is empty
        grid[r][c] = 1; // Set the cell to 1 (filled with water)
        numDrops++; // Increment the number of drops
        if (numDrops == DROPS) { // If we've reached the maximum number of drops
            printf("Percolation occurs at %d drops.\n", numDrops);
            exit(0); // Exit the program
        }
    }
}

void percolate() {
    int count = 0; // Initialize the count to 0
    for (int i = 0; i < ROWS; i++) { // For each row
        for (int j = 0; j < COLS; j++) { // For each column
            if (grid[i][j] == 1) { // If the cell is filled with water
                count++; // Increment the count
            }
        }
    }
    if (count > 0) { // If there are any filled cells
        drop(); // Drop another water droplet
    }
}

int main() {
    init(); // Initialize the grid
    for (int i = 0; i < DROPS; i++) { // For the maximum number of drops
        percolate(); // Percolate water through the grid
    }
    return 0;
}