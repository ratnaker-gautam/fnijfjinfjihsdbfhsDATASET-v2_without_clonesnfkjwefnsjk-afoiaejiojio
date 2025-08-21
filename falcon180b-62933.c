//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define M 1000

int grid[N][N];
int count = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void display() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, k, l;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 1) {
                x = rand() % 3 - 1 + i;
                y = rand() % 3 - 1 + j;
                if (x >= 0 && x < N && y >= 0 && y < N && grid[x][y] == 0) {
                    grid[x][y] = 1;
                    count++;
                }
            }
        }
    }
}

int main() {
    init();
    display();
    for (int i = 0; i < M; i++) {
        percolate();
        display();
        printf("Percolation count: %d\n", count);
    }
    return 0;
}