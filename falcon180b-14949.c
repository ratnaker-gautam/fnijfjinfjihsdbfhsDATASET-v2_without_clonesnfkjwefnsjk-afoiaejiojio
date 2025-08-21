//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int num_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[y][x - 1]) count++;
    if (x < WIDTH - 1 && grid[y][x + 1]) count++;
    if (y > 0 && grid[y - 1][x]) count++;
    if (y < HEIGHT - 1 && grid[y + 1][x]) count++;
    if (x > 0 && y > 0 && grid[y - 1][x - 1]) count++;
    if (x < WIDTH - 1 && y > 0 && grid[y - 1][x + 1]) count++;
    if (x > 0 && y < HEIGHT - 1 && grid[y + 1][x - 1]) count++;
    if (x < WIDTH - 1 && y < HEIGHT - 1 && grid[y + 1][x + 1]) count++;
    return count;
}

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void percolate() {
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 0 && num_neighbors(x, y) == THRESHOLD) {
            grid[x][y] = 1;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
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
    percolate();
    print_grid();
    return 0;
}