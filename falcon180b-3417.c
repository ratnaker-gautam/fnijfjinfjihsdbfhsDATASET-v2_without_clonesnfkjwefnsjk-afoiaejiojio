//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int check_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }
    if (x < WIDTH - 1 && grid[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }
    if (y < HEIGHT - 1 && grid[x][y + 1] == 1) {
        count++;
    }
    return count;
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            count++;
        }
    }
    print_grid();
    while (count < THRESHOLD) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            int neighbors = check_neighbors(x, y);
            if (neighbors == THRESHOLD) {
                grid[x][y] = 1;
                count++;
            }
        }
    }
    print_grid();
    return 0;
}