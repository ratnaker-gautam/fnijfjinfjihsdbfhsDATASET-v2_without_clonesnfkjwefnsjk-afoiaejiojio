//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000

int grid[SIZE][SIZE];
int numDrops = 0;

void initGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void drawGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count == 0) {
        printf("No more drops needed.\n");
        return;
    }
    srand(time(NULL));
    int r = rand() % SIZE;
    int c = rand() % SIZE;
    if (grid[r][c]!= 1) {
        grid[r][c] = 1;
        numDrops++;
    }
}

int main() {
    initGrid();
    for (int i = 0; i < DROPS; i++) {
        percolate();
        drawGrid();
    }
    printf("Total drops: %d\n", numDrops);
    return 0;
}