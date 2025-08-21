//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];

void init() {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void display() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;

    if (x > 0 && grid[x - 1][y] == 1) {
        count++;
    }

    if (x < HEIGHT - 1 && grid[x + 1][y] == 1) {
        count++;
    }

    if (y > 0 && grid[x][y - 1] == 1) {
        count++;
    }

    if (y < WIDTH - 1 && grid[x][y + 1] == 1) {
        count++;
    }

    return count;
}

int main() {
    init();

    int drops = 0;

    while (drops < DROPS) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;

        if (grid[x][y] == 0 && count_neighbors(x, y) == THRESHOLD) {
            grid[x][y] = 1;
            drops++;
        }
    }

    display();

    return 0;
}