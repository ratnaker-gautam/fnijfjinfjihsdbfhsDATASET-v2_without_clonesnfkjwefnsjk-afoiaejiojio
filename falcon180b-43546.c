//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int top = 0;
int bottom = HEIGHT - 1;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    grid[0][0] = 1;
    grid[HEIGHT - 1][WIDTH - 1] = 1;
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

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) count++;
    if (x < WIDTH - 1 && grid[x + 1][y] == 1) count++;
    if (y > 0 && grid[x][y - 1] == 1) count++;
    if (y < HEIGHT - 1 && grid[x][y + 1] == 1) count++;
    return count;
}

void percolate() {
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        if (grid[y][x] == 0 && y > bottom) {
            grid[y][x] = 1;
            if (count_neighbors(x, y) >= THRESHOLD) {
                grid[y - 1][x] = 1;
            }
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