//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000

int grid[ROWS][COLS];
int numDrops;
int numFilled;

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }
    numDrops = 0;
    numFilled = 0;
}

void drop() {
    int x = rand() % ROWS;
    int y = rand() % COLS;
    if (grid[x][y] == 0 && x > 0 && grid[x - 1][y] == 1) {
        grid[x][y] = 1;
        numFilled++;
    }
    numDrops++;
}

void display() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        drop();
    }
    display();
    printf("Number of drops: %d\n", numDrops);
    printf("Number of filled cells: %d\n", numFilled);
    return 0;
}