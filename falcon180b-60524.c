//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define DROPS 100
#define THRESHOLD 0.5

int grid[HEIGHT][WIDTH];
int count = 0;
double threshold = THRESHOLD;

void init() {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            grid[i][j] = 0;
        }
    }
}

void addWater() {
    int x = rand() % HEIGHT;
    int y = rand() % WIDTH;
    grid[x][y] = 1;
    count++;
}

int checkNeighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }
    if (x < HEIGHT - 1 && grid[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }
    if (y < WIDTH - 1 && grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

int main() {
    srand(time(NULL));
    init();
    int i;
    for (i = 0; i < DROPS; ++i) {
        addWater();
        printf("Dropped water at (%d, %d)\n", rand() % HEIGHT, rand() % WIDTH);
        if (checkNeighbors(rand() % HEIGHT, rand() % WIDTH) >= 2) {
            printf("Water is flowing at (%d, %d)\n", rand() % HEIGHT, rand() % WIDTH);
        }
    }
    printf("Total water dropped: %d\n", count);
    return 0;
}