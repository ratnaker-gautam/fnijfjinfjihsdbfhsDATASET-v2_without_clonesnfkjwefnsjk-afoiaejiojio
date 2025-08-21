//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH]; // 1 = open, 0 = closed
int count = 0; // number of open cells

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            grid[i][j] = 1;
        }
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return;
    }
    if (grid[x][y]!= 1) {
        return;
    }
    ++count;
    grid[x][y] = 0;
    if (x > 0 && grid[x-1][y] == 1) {
        percolate(x-1, y);
    }
    if (x < HEIGHT-1 && grid[x+1][y] == 1) {
        percolate(x+1, y);
    }
    if (y > 0 && grid[x][y-1] == 1) {
        percolate(x, y-1);
    }
    if (y < WIDTH-1 && grid[x][y+1] == 1) {
        percolate(x, y+1);
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; ++i) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 1) {
            percolate(x, y);
        }
    }
    printf("Percentage of open cells: %.2f%%\n", (float)count/DROPS*100);
    return 0;
}