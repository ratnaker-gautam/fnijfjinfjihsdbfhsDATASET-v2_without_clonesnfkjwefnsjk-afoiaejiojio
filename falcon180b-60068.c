//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops;
int topRow, bottomRow;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    topRow = 0;
    bottomRow = ROWS - 1;
}

void percolate() {
    for (int i = topRow; i <= bottomRow; i++) {
        for (int j = 0; j < COLS; j++) {
            int count = 0;
            if (i > 0 && grid[i - 1][j] == 1) count++;
            if (i < ROWS - 1 && grid[i + 1][j] == 1) count++;
            if (j > 0 && grid[i][j - 1] == 1) count++;
            if (j < COLS - 1 && grid[i][j + 1] == 1) count++;

            if (count == THRESHOLD && grid[i][j] == 0) {
                grid[i][j] = 1;
                numDrops++;
            }
        }
    }
}

void printGrid() {
    for (int i = topRow; i <= bottomRow; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", grid[i][j] == 1? '#' : '.');
        }
        printf("\n");
    }
}

int main() {
    initGrid();
    int drops = 0;

    while (drops < DROPS) {
        percolate();
        printGrid();
        drops++;
    }

    printf("Total drops: %d\n", numDrops);
    return 0;
}