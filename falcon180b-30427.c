//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2);
        }
    }
}

void draw() {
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

int check(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 0;
    }
    return 1;
}

void percolate() {
    int x, y, k = 0;
    while (k < DROPS) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        if (grid[y][x] == 0 && check(x, y - 1) && grid[y - 1][x] == 1) {
            grid[y][x] = 1;
            grid[y - 1][x] = 0;
            k++;
        }
    }
}

int main() {
    init();
    draw();
    percolate();
    draw();
    return 0;
}