//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define M 8
#define P 0.5
#define T 100

int grid[N][N];
int top[N];
int bottom[N];
int left[N];
int right[N];
int count;

void init() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }
    for (int i = 0; i < N; i++) {
        top[i] = -1;
        bottom[i] = -1;
        left[i] = -1;
        right[i] = -1;
    }
    count = 0;
}

void percolate(int x, int y) {
    if (x < 0 || x >= N || y < 0 || y >= N) {
        return;
    }
    if (grid[x][y] == 1) {
        return;
    }
    grid[x][y] = 1;
    count++;
    if (x > 0 && grid[x-1][y] == 1) {
        right[x-1] = y;
        left[x] = y;
    }
    if (x < N-1 && grid[x+1][y] == 1) {
        left[x] = y;
        right[x+1] = y;
    }
    if (y > 0 && grid[x][y-1] == 1) {
        bottom[x] = y-1;
        top[y-1] = x;
    }
    if (y < N-1 && grid[x][y+1] == 1) {
        top[x] = y+1;
        bottom[y+1] = x;
    }
    percolate(x-1, y);
    percolate(x+1, y);
    percolate(x, y-1);
    percolate(x, y+1);
}

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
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
    init();
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            if (rand() % 100 < P) {
                percolate(i, j);
            }
        }
    }
    print_grid();
    printf("Total number of sites occupied: %d\n", count);
    return 0;
}