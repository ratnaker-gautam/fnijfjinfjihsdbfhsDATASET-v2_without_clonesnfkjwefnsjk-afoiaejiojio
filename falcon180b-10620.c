//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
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
    grid[HEIGHT - 1][WIDTH - 1] = 1;
    grid[HEIGHT - 1][WIDTH - 2] = 1;
    grid[HEIGHT - 1][WIDTH - 3] = 1;
    grid[HEIGHT - 1][WIDTH - 4] = 1;
}

void percolate() {
    int x, y, nx, ny;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if (grid[x][y] == 1) {
            count++;
            grid[x][y] = 0;
            nx = x + 1;
            ny = y;
            while (nx < HEIGHT && grid[nx][ny] == 1) {
                grid[nx][ny] = 0;
                nx++;
            }
            ny = y + 1;
            while (ny < WIDTH && grid[x][ny] == 1) {
                grid[x][ny] = 0;
                ny++;
            }
        }
    }
}

void display() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    percolate();
    display();
    printf("Total drops = %d\n", DROPS);
    printf("Total percolation = %d\n", count);
    return 0;
}