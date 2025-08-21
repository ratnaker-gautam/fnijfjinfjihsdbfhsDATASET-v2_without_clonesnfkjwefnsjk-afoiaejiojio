//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define M 1000
#define D 0.7

int grid[N][N];
int top[N][N];
int bottom[N][N];
int left[N][N];
int right[N][N];

void init() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int count = 0;
    while (count < M) {
        int i = rand() % N;
        int j = rand() % N;
        if (grid[i][j] == 1) {
            if (top[i][j] == 0 && grid[i-1][j] == 1) {
                grid[i][j] = 0;
                grid[i-1][j] = 1;
                count++;
            } else if (bottom[i][j] == 0 && grid[i+1][j] == 1) {
                grid[i][j] = 0;
                grid[i+1][j] = 1;
                count++;
            } else if (left[i][j] == 0 && grid[i][j-1] == 1) {
                grid[i][j] = 0;
                grid[i][j-1] = 1;
                count++;
            } else if (right[i][j] == 0 && grid[i][j+1] == 1) {
                grid[i][j] = 0;
                grid[i][j+1] = 1;
                count++;
            }
        }
    }
}

int main() {
    init();
    print_grid();
    percolate();
    print_grid();
    return 0;
}