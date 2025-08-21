//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 1000
#define TOP 0
#define BOTTOM 1

int grid[SIZE][SIZE];
int numDrops;

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    numDrops = 0;
}

void drop() {
    int x = rand() % SIZE;
    int y = rand() % SIZE;
    if (grid[x][y] == TOP) {
        grid[x][y] = BOTTOM;
        numDrops++;
    }
}

void percolate() {
    int x, y;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == BOTTOM) {
                x = i - 1;
                y = j;
                while (x >= 0 && grid[x][y] == BOTTOM) {
                    grid[x][y] = BOTTOM;
                    x--;
                }
                x = i + 1;
                y = j;
                while (x < SIZE && grid[x][y] == BOTTOM) {
                    grid[x][y] = BOTTOM;
                    x++;
                }
                y = j - 1;
                while (y >= 0 && grid[i][y] == BOTTOM) {
                    grid[i][y] = BOTTOM;
                    y--;
                }
                y = j + 1;
                while (y < SIZE && grid[i][y] == BOTTOM) {
                    grid[i][y] = BOTTOM;
                    y++;
                }
            }
        }
    }
}

void printGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == TOP) {
                printf(" ");
            } else {
                printf("#");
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
    percolate();
    printGrid();
    printf("Number of Drops: %d\n", numDrops);
    return 0;
}