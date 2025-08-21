//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define N 1000

int grid[SIZE][SIZE];
int top[SIZE];
int bottom[SIZE];
int left[SIZE];
int right[SIZE];
int count = 0;

void init() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        top[i] = -1;
        bottom[i] = -1;
        left[i] = -1;
        right[i] = -1;
    }
    for (i = 0; i < N; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        grid[x][y] = 1;
    }
}

void draw() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                if (top[i] == -1 && left[j] == -1) {
                    top[i] = 1;
                    left[j] = 1;
                } else if (top[i] == -1 && right[j] == -1) {
                    top[i] = 1;
                    right[j] = 1;
                } else if (bottom[i] == -1 && left[j] == -1) {
                    bottom[i] = 1;
                    left[j] = 1;
                } else if (bottom[i] == -1 && right[j] == -1) {
                    bottom[i] = 1;
                    right[j] = 1;
                }
            }
        }
    }
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1 && top[i] == 1 && bottom[i] == 1 && left[j] == 1 && right[j] == 1) {
                grid[i][j] = 0;
                count++;
            }
        }
    }
}

int main() {
    int i, j;
    init();
    draw();
    percolate();
    printf("Percolation completed in %d steps\n", count);
    return 0;
}