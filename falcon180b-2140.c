//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: mind-bending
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
            grid[i][j] = rand() % 2;
        }
    }
}

void display() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j]) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int check(int x, int y) {
    if (x < 0 || x >= HEIGHT || y < 0 || y >= WIDTH) {
        return 0;
    }

    return grid[x][y];
}

void percolate(int x, int y) {
    if (check(x, y)) {
        grid[x][y] = 0;
        count++;
    }
}

void drop() {
    int x = rand() % HEIGHT;
    int y = rand() % WIDTH;

    if (check(x, y)) {
        percolate(x, y);
    }
}

int main() {
    init();

    int i;
    for (i = 0; i < DROPS; i++) {
        drop();
    }

    display();

    printf("Total drops: %d\n", DROPS);
    printf("Total percolations: %d\n", count);

    return 0;
}