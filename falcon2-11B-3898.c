//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

// Function to check if a cell is connected to a neighbor
int isConnected(int grid[8][8], int x, int y) {
    if (x < 0 || x >= 8 || y < 0 || y >= 8) {
        return 0;
    }

    return (grid[x][y] == 1 && isConnected(grid, x - 1, y - 1) && isConnected(grid, x - 1, y) && isConnected(grid, x - 1, y + 1) && isConnected(grid, x, y - 1) && isConnected(grid, x, y + 1) && isConnected(grid, x + 1, y - 1) && isConnected(grid, x + 1, y) && isConnected(grid, x + 1, y + 1));
}

// Function to simulate percolation
void percolate(int grid[8][8]) {
    int count = 0;
    int i, j;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (isConnected(grid, i, j)) {
                count++;
            }
        }
    }

    printf("Percolation Simulation Result: %d\n", count);
}

int main() {
    // Create an empty grid
    int grid[8][8] = {0};

    // Set some cells to 1 to simulate the percolation process
    grid[0][0] = 1;
    grid[0][1] = 1;
    grid[1][0] = 1;
    grid[1][1] = 1;
    grid[2][0] = 1;
    grid[2][1] = 1;
    grid[3][0] = 1;
    grid[3][1] = 1;
    grid[4][0] = 1;
    grid[4][1] = 1;
    grid[5][0] = 1;
    grid[5][1] = 1;
    grid[6][0] = 1;
    grid[6][1] = 1;
    grid[7][0] = 1;
    grid[7][1] = 1;

    // Call the percolate function to simulate the percolation process
    percolate(grid);

    return 0;
}