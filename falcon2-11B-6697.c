//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int grid[ROWS][COLS];

void initializeGrid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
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

void step() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int count = 0;
            int left = i > 0? grid[i - 1][j] : 0;
            int right = i < ROWS - 1? grid[i + 1][j] : 0;
            int top = j > 0? grid[i][j - 1] : 0;
            int bottom = j < COLS - 1? grid[i][j + 1] : 0;
            int alive = grid[i][j] == 1;
            if (alive) {
                count += left + right + top + bottom;
            } else {
                count += (left == 3 || right == 3 || top == 3 || bottom == 3);
            }
            grid[i][j] = count;
        }
    }
}

int main() {
    srand(time(NULL));
    initializeGrid();
    printGrid();
    for (int i = 0; i < 100; i++) {
        step();
        printGrid();
        printf("\n");
    }
    return 0;
}