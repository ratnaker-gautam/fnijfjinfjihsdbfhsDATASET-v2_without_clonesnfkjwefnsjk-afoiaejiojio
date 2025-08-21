//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 5

int grid[N][M];
int num_filled = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void display() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (grid[i][j]) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y]) {
        count++;
    }
    if (y > 0 && grid[x][y - 1]) {
        count++;
    }
    if (x < N - 1 && grid[x + 1][y]) {
        count++;
    }
    if (y < M - 1 && grid[x][y + 1]) {
        count++;
    }
    return count;
}

void percolate() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (grid[i][j] && count_neighbors(i, j) == 0) {
                grid[i][j] = 0;
                num_filled--;
            }
        }
    }
}

int main() {
    init();
    display();

    while (num_filled > 0) {
        percolate();
        display();
    }

    return 0;
}