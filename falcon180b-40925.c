//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define DROPS 5000
#define THRESHOLD 0.5

int grid[WIDTH][HEIGHT];
int num_drops = 0;

void init_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    if (grid[x][y] == 1) {
        return;
    }
    if (num_drops >= DROPS) {
        return;
    }
    grid[x][y] = 1;
    num_drops++;
    if (y > 0 && grid[x][y-1] == 0) {
        percolate(x, y-1);
    }
    if (y < HEIGHT-1 && grid[x][y+1] == 0) {
        percolate(x, y+1);
    }
    if (x > 0 && grid[x-1][y] == 0) {
        percolate(x-1, y);
    }
    if (x < WIDTH-1 && grid[x+1][y] == 0) {
        percolate(x+1, y);
    }
}

void print_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (grid[x][y] == 0) {
            percolate(x, y);
        }
    }
    printf("Percolation completed with %d drops.\n", num_drops);
    print_grid();
    return 0;
}