//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

int grid[SIZE][SIZE];

void initGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void printGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void addWater(int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }
    if (grid[x][y] == 0) {
        grid[x][y] = 1;
        addWater(x - 1, y);
        addWater(x + 1, y);
        addWater(x, y - 1);
        addWater(x, y + 1);
    }
}

void percolate() {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 0) {
        printf("No water in the grid.\n");
        return;
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                grid[i][j] = 0;
            }
        }
    }
    addWater(0, 0);
    printGrid();
    printf("Percolation completed in %d steps.\n", count);
}

int main() {
    srand(time(NULL));
    initGrid();
    for (int i = 0; i < 10; i++) {
        addWater(rand() % SIZE, rand() % SIZE);
    }
    percolate();
    return 0;
}