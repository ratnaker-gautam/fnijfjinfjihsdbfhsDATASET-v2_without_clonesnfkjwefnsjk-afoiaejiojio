//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3
#define EMPTY '.'
#define FULL '#'
#define DROP '*'

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

void display() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void drop(int x, int y) {
    if (grid[y][x] == EMPTY) {
        grid[y][x] = DROP;
        if (check(x, y)) {
            grid[y][x] = FULL;
            count++;
        } else {
            grid[y][x] = EMPTY;
        }
    }
}

int check(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return 0;
    }
    if (grid[y][x] == FULL) {
        return 1;
    }
    if (grid[y][x] == DROP) {
        return 0;
    }
    return 0;
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        drop(x, y);
    }
    display();
    printf("Total drops: %d\n", count);
    return 0;
}