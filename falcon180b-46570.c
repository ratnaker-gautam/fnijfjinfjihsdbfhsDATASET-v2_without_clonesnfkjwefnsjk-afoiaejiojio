//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 500
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d", grid[i][j]);
        }
        printf("\n");
    }
}

int check(int x, int y) {
    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH) {
        return 1;
    }
    return 0;
}

void percolate(int x, int y) {
    if (grid[x][y] == 1) {
        count++;
    }
    grid[x][y] = 1;
    if (check(x - 1, y) && grid[x - 1][y] == 0) {
        percolate(x - 1, y);
    }
    if (check(x + 1, y) && grid[x + 1][y] == 0) {
        percolate(x + 1, y);
    }
    if (check(x, y - 1) && grid[x][y - 1] == 0) {
        percolate(x, y - 1);
    }
    if (check(x, y + 1) && grid[x][y + 1] == 0) {
        percolate(x, y + 1);
    }
}

int main() {
    init();
    draw();
    int drops = 0;
    while (drops < DROPS && count < THRESHOLD * HEIGHT * WIDTH) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            count++;
            drops++;
        }
    }
    draw();
    printf("Drops: %d, Percolations: %d\n", drops, count);
    return 0;
}