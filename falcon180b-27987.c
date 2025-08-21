//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 100

int grid[SIZE][SIZE];
int n;
int top;
int left;
int right;
int bottom;

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    n = 0;
    top = 0;
    left = 0;
    right = SIZE - 1;
    bottom = SIZE - 1;
}

void draw() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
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
    int x, y;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                if (i == top && grid[i - 1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i - 1][j] = 1;
                    top--;
                } else if (i == bottom && grid[i + 1][j] == 1) {
                    grid[i][j] = 0;
                    grid[i + 1][j] = 1;
                    bottom++;
                } else if (j == left && grid[i][j - 1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j - 1] = 1;
                    left--;
                } else if (j == right && grid[i][j + 1] == 1) {
                    grid[i][j] = 0;
                    grid[i][j + 1] = 1;
                    right++;
                }
            }
        }
    }
}

int main() {
    init();
    draw();
    while (n < SIZE * SIZE) {
        percolate();
        n++;
        draw();
        usleep(50000);
    }
    return 0;
}