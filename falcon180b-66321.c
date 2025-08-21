//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100 // Size of the grid
#define DROPS 1000 // Number of water drops
#define THRESHOLD 3 // Threshold for water to flow

int grid[SIZE][SIZE]; // The grid
int numDrops; // Number of water drops

void initGrid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0; // 0 represents no water
        }
    }
}

void addWater(int x, int y) {
    grid[x][y] = 1; // 1 represents water
}

int countAdjWater(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) count++;
    if (x < SIZE - 1 && grid[x + 1][y] == 1) count++;
    if (y > 0 && grid[x][y - 1] == 1) count++;
    if (y < SIZE - 1 && grid[x][y + 1] == 1) count++;
    return count;
}

void percolate() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                int count = countAdjWater(i, j);
                if (count >= THRESHOLD) {
                    for (int k = 0; k < count; k++) {
                        int x = i + rand() % 2 - 1;
                        int y = j + rand() % 2 - 1;
                        addWater(x, y);
                    }
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initGrid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        addWater(x, y);
    }
    percolate();
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}