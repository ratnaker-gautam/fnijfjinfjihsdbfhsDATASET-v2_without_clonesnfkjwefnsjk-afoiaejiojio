//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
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
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, nx, ny, cnt = 0;
    while (cnt < DROPS) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (grid[x][y] == 1) {
            cnt++;
            nx = x - 1;
            ny = y - 1;
            while (nx >= 0 && grid[nx][ny] == 1) {
                grid[x][y] = 0;
                grid[nx][ny] = 0;
                nx--;
                ny--;
            }
            nx = x + 1;
            ny = y + 1;
            while (nx < HEIGHT && grid[nx][ny] == 1) {
                grid[x][y] = 0;
                grid[nx][ny] = 0;
                nx++;
                ny++;
            }
        }
    }
}

void check() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        percolate();
        draw();
    }
    check();
    printf("Total drops: %d\n", DROPS);
    printf("Count: %d\n", count);
    return 0;
}