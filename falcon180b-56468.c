//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops;
int numConnected;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int countConnected(int r, int c) {
    int count = 1;
    grid[r][c] = 1;
    if (r > 0 && grid[r - 1][c] == 1) count += countConnected(r - 1, c);
    if (r < ROWS - 1 && grid[r + 1][c] == 1) count += countConnected(r + 1, c);
    if (c > 0 && grid[r][c - 1] == 1) count += countConnected(r, c - 1);
    if (c < COLS - 1 && grid[r][c + 1] == 1) count += countConnected(r, c + 1);
    return count;
}

int main() {
    initGrid();
    printGrid();

    int drops = 0;
    while (numDrops < DROPS && numConnected < THRESHOLD) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (grid[r][c] == 0) {
            grid[r][c] = 1;
            numDrops++;
            int connected = countConnected(r, c);
            if (connected > numConnected) {
                numConnected = connected;
            }
        }
        drops++;
    }

    printf("\nNumber of drops: %d\n", drops);
    printf("Number of connected drops: %d\n", numConnected);

    return 0;
}