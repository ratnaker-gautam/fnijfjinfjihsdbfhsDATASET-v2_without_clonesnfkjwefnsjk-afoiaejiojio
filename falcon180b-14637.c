//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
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

void percolate(int x, int y) {
    if (y == HEIGHT - 1) {
        count++;
    }
    if (check(x, y + 1) && grid[y + 1][x] == 0) {
        grid[y][x] = 0;
        grid[y + 1][x] = 1;
    } else if (check(x + 1, y) && grid[y][x + 1] == 0) {
        grid[y][x] = 0;
        grid[y][x + 1] = 1;
    }
}

int main() {
    init();
    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;
        if (grid[y][x] == 0) {
            grid[y][x] = 1;
            percolate(x, y);
        }
    }
    draw();
    printf("Total drops: %d\n", DROPS);
    printf("Total percolations: %d\n", count);
    return 0;
}